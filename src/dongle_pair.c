/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_pair.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gustde-s <gustde-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 17:15:00 by gustde-s          #+#    #+#             */
/*   Updated: 2026/12/08 17:15:00 by gustde-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	enqueue_both(t_coder *coder, t_dongle *first, t_dongle *second)
{
	t_request	req;

	req.coder_id = coder->id;
	req.deadline = get_coder_deadline(coder);
	pthread_mutex_lock(&first->mutex);
	pthread_mutex_lock(&second->mutex);
	if (is_sim_stopped(coder->sim))
	{
		pthread_mutex_unlock(&second->mutex);
		pthread_mutex_unlock(&first->mutex);
		return (1);
	}
	req.arrival_order = first->next_order++;
	heap_push(&first->queue, req);
	req.arrival_order = second->next_order++;
	heap_push(&second->queue, req);
	pthread_mutex_unlock(&second->mutex);
	pthread_mutex_unlock(&first->mutex);
	return (0);
}

static int	claim_both(t_dongle *first, t_dongle *second)
{
	heap_pop(&first->queue, NULL);
	heap_pop(&second->queue, NULL);
	first->in_use = 1;
	second->in_use = 1;
	pthread_mutex_unlock(&second->mutex);
	pthread_mutex_unlock(&first->mutex);
	return (0);
}

static int	wait_for_both(t_coder *coder, t_dongle *first, t_dongle *second)
{
	long	now;

	while (1)
	{
		pthread_mutex_lock(&first->mutex);
		pthread_mutex_lock(&second->mutex);
		if (is_sim_stopped(coder->sim))
		{
			pthread_mutex_unlock(&second->mutex);
			pthread_mutex_unlock(&first->mutex);
			return (1);
		}
		now = get_time_ms();
		if (is_dongle_ready(first, coder->id, now)
			&& is_dongle_ready(second, coder->id, now))
			return (claim_both(first, second));
		if (!is_dongle_ready(first, coder->id, now))
			wait_on_dongle(first, second, coder->id, now);
		else
			wait_on_dongle(second, first, coder->id, now);
	}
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
	if (enqueue_both(coder, first, second) != 0)
		return (1);
	if (wait_for_both(coder, first, second) != 0)
		return (1);
	log_status(coder->sim, coder->id, "has taken a dongle");
	log_status(coder->sim, coder->id, "has taken a dongle");
	return (0);
}

void	release_both_dongles(t_coder *coder)
{
	release_dongle(coder, coder->left_dongle);
	release_dongle(coder, coder->right_dongle);
}
