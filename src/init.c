/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gustde-s <gustde-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:58:35 by gustde-s          #+#    #+#             */
/*   Updated: 2026/12/08 16:58:36 by gustde-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	init_one_dongle(t_sim *sim, int i)
{
	sim->dongles[i].id = i;
	if (heap_init(&sim->dongles[i].queue, sim->cfg.num_coders,
			sim->cfg.scheduler) != 0)
		return (1);
	if (pthread_mutex_init(&sim->dongles[i].mutex, NULL) != 0)
	{
		heap_destroy(&sim->dongles[i].queue);
		return (1);
	}
	if (pthread_cond_init(&sim->dongles[i].cond, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->dongles[i].mutex);
		heap_destroy(&sim->dongles[i].queue);
		return (1);
	}
	return (0);
}

static int	init_dongles(t_sim *sim)
{
	int	i;

	sim->dongles = malloc(sizeof(t_dongle) * sim->cfg.num_coders);
	if (!sim->dongles)
		return (1);
	memset(sim->dongles, 0, sizeof(t_dongle) * sim->cfg.num_coders);
	i = 0;
	while (i < sim->cfg.num_coders)
	{
		if (init_one_dongle(sim, i) != 0)
			return (1);
		sim->dongles_init++;
		i++;
	}
	return (0);
}

static int	init_coders(t_sim *sim)
{
	int	i;
	int	n;

	n = sim->cfg.num_coders;
	sim->coders = malloc(sizeof(t_coder) * n);
	if (!sim->coders)
		return (1);
	memset(sim->coders, 0, sizeof(t_coder) * n);
	i = 0;
	while (i < n)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].last_compile_start = sim->start_time_ms;
		sim->coders[i].left_dongle = &sim->dongles[i];
		sim->coders[i].right_dongle = &sim->dongles[(i + 1) % n];
		sim->coders[i].sim = sim;
		if (pthread_mutex_init(&sim->coders[i].state_mutex, NULL) != 0)
			return (1);
		sim->coders_init++;
		i++;
	}
	return (0);
}

int	init_sim(t_sim *sim, const t_config *cfg)
{
	memset(sim, 0, sizeof(t_sim));
	sim->cfg = *cfg;
	sim->start_time_ms = get_time_ms();
	if (pthread_mutex_init(&sim->stop_mutex, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&sim->log_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->stop_mutex);
		return (1);
	}
	if (init_dongles(sim) != 0 || init_coders(sim) != 0)
	{
		cleanup_sim(sim);
		return (1);
	}
	return (0);
}
