/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gustde-s <gustde-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:58:58 by gustde-s          #+#    #+#             */
/*   Updated: 2026/12/08 16:58:59 by gustde-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000L) + (tv.tv_usec / 1000L));
}

long	get_elapsed_ms(t_sim *sim)
{
	return (get_time_ms() - sim->start_time_ms);
}

void	ms_to_timespec(long abs_ms, struct timespec *ts)
{
	ts->tv_sec = abs_ms / 1000L;
	ts->tv_nsec = (abs_ms % 1000L) * 1000000L;
}

void	precise_sleep_ms(t_sim *sim, long duration_ms)
{
	long	target;
	long	remaining;

	if (duration_ms <= 0)
		return ;
	target = get_time_ms() + duration_ms;
	while (!is_sim_stopped(sim))
	{
		remaining = target - get_time_ms();
		if (remaining <= 0)
			break ;
		if (remaining > 2)
			usleep(500);
		else
			usleep(100);
	}
}
