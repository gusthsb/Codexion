/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gustde-s <gustde-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:58:22 by gustde-s          #+#    #+#             */
/*   Updated: 2026/12/08 16:58:23 by gustde-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	wait_for_dongle(t_coder *coder, t_dongle *dongle, t_request req)
{
	t_request		top;
	struct timespec	ts;
	long			now;

	while (!is_sim_stopped(coder->sim))
	{
		now = get_time_ms();
		if (!dongle->in_use && heap_peek(&dongle->queue, &top) == 0
			&& top.coder_id == coder->id
			&& top.arrival_order == req.arrival_order)
		{
			if (now >= dongle->cooldown_until)
			{
				heap_pop(&dongle->queue, NULL);
				dongle->in_use = 1;
				return (0);
			}
			ms_to_timespec(dongle->cooldown_until, &ts);
			pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &ts);
		}
		else
			pthread_cond_wait(&dongle->cond, &dongle->mutex);
	}
	return (1);
}

int	acquire_dongle(t_coder *coder, t_dongle *dongle)
{
	t_request	req;
	int			status;

	pthread_mutex_lock(&coder->state_mutex);
	req.deadline = coder->last_compile_start + coder->sim->cfg.time_to_burnout;
	pthread_mutex_unlock(&coder->state_mutex);
	req.coder_id = coder->id;
	pthread_mutex_lock(&dongle->mutex);
	if (is_sim_stopped(coder->sim))
	{
		pthread_mutex_unlock(&dongle->mutex);
		return (1);
	}
	req.arrival_order = dongle->next_order++;
	heap_push(&dongle->queue, req);
	status = wait_for_dongle(coder, dongle, req);
	pthread_mutex_unlock(&dongle->mutex);
	if (status == 0)
		log_status(coder->sim, coder->id, "has taken a dongle");
	return (status);
}

void	release_dongle(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->in_use = 0;
	dongle->cooldown_until = get_time_ms() + coder->sim->cfg.dongle_cooldown;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mutex);
}

int	acquire_both_dongles(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;

	if (coder->left_dongle->id < coder->right_dongle->id)
	{
		first = coder->left_dongle;
		second = coder->right_dongle;
	}
	else
	{
		first = coder->right_dongle;
		second = coder->left_dongle;
	}
	if (acquire_dongle(coder, first) != 0)
		return (1);
	if (acquire_dongle(coder, second) != 0)
	{
		release_dongle(coder, first);
		return (1);
	}
	return (0);
}

void	release_both_dongles(t_coder *coder)
{
	release_dongle(coder, coder->left_dongle);
	release_dongle(coder, coder->right_dongle);
}
