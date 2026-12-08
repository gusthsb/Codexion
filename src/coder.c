/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gustde-s <gustde-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:58:15 by gustde-s          #+#    #+#             */
/*   Updated: 2026/12/08 16:58:16 by gustde-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	*run_single_coder(t_coder *coder)
{
	if (acquire_dongle(coder, coder->left_dongle) != 0)
		return (NULL);
	while (!is_sim_stopped(coder->sim))
		usleep(500);
	release_dongle(coder, coder->left_dongle);
	return (NULL);
}

static int	run_compile_phase(t_coder *coder)
{
	t_sim	*sim;

	sim = coder->sim;
	if (acquire_both_dongles(coder) != 0)
		return (1);
	pthread_mutex_lock(&coder->state_mutex);
	coder->last_compile_start = get_time_ms();
	pthread_mutex_unlock(&coder->state_mutex);
	log_status(sim, coder->id, "is compiling");
	precise_sleep_ms(sim, sim->cfg.time_to_compile);
	pthread_mutex_lock(&coder->state_mutex);
	coder->compile_count++;
	pthread_mutex_unlock(&coder->state_mutex);
	release_both_dongles(coder);
	return (0);
}

static void	edf_yield_if_safe(t_coder *coder)
{
	t_sim	*sim;
	long	slack;

	sim = coder->sim;
	if (sim->cfg.scheduler != POLICY_EDF || sim->cfg.num_coders % 2 == 0)
		return ;
	pthread_mutex_lock(&coder->state_mutex);
	slack = (coder->last_compile_start + sim->cfg.time_to_burnout)
		- get_time_ms();
	pthread_mutex_unlock(&coder->state_mutex);
	if (slack > sim->cfg.time_to_compile + 10)
		usleep(1000);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;
	t_sim	*sim;

	coder = (t_coder *)arg;
	sim = coder->sim;
	if (sim->cfg.num_coders == 1)
		return (run_single_coder(coder));
	if (coder->id % 2 == 0)
		usleep(500);
	while (!is_sim_stopped(sim))
	{
		if (run_compile_phase(coder) != 0 || is_sim_stopped(sim))
			break ;
		log_status(sim, coder->id, "is debugging");
		precise_sleep_ms(sim, sim->cfg.time_to_debug);
		if (is_sim_stopped(sim))
			break ;
		log_status(sim, coder->id, "is refactoring");
		precise_sleep_ms(sim, sim->cfg.time_to_refactor);
		edf_yield_if_safe(coder);
	}
	return (NULL);
}
