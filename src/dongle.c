/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gustde-s <gustde-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:58:22 by gustde-s          #+#    #+#             */
/*   Updated: 2026/12/08 17:15:00 by gustde-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_coder_deadline(t_coder *coder)
{
	long	deadline;

	pthread_mutex_lock(&coder->state_mutex);
	deadline = coder->last_compile_start + coder->sim->cfg.time_to_burnout;
	pthread_mutex_unlock(&coder->state_mutex);
	return (deadline);
}

int	is_dongle_ready(t_dongle *dongle, int coder_id, long now)
{
	t_request	top;

	if (dongle->in_use || now < dongle->cooldown_until)
		return (0);
	if (heap_peek(&dongle->queue, &top) != 0)
		return (0);
	return (top.coder_id == coder_id);
}

void	wait_on_dongle(t_dongle *wait_d, t_dongle *drop_d, int id, long now)
{
	t_request		top;
	struct timespec	ts;

	if (drop_d)
		pthread_mutex_unlock(&drop_d->mutex);
	if (!wait_d->in_use && now < wait_d->cooldown_until
		&& heap_peek(&wait_d->queue, &top) == 0 && top.coder_id == id)
	{
		ms_to_timespec(wait_d->cooldown_until, &ts);
		pthread_cond_timedwait(&wait_d->cond, &wait_d->mutex, &ts);
	}
	else
		pthread_cond_wait(&wait_d->cond, &wait_d->mutex);
	pthread_mutex_unlock(&wait_d->mutex);
}

int	acquire_dongle(t_coder *coder, t_dongle *dongle)
{
	t_request	req;
	long		now;

	req.coder_id = coder->id;
	req.deadline = get_coder_deadline(coder);
	pthread_mutex_lock(&dongle->mutex);
	req.arrival_order = dongle->next_order++;
	heap_push(&dongle->queue, req);
	while (!is_sim_stopped(coder->sim))
	{
		now = get_time_ms();
		if (is_dongle_ready(dongle, coder->id, now))
		{
			heap_pop(&dongle->queue, NULL);
			dongle->in_use = 1;
			pthread_mutex_unlock(&dongle->mutex);
			log_status(coder->sim, coder->id, "has taken a dongle");
			return (0);
		}
		wait_on_dongle(dongle, NULL, coder->id, now);
		pthread_mutex_lock(&dongle->mutex);
	}
	pthread_mutex_unlock(&dongle->mutex);
	return (1);
}

void	release_dongle(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->in_use = 0;
	dongle->cooldown_until = get_time_ms() + coder->sim->cfg.dongle_cooldown;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mutex);
}
