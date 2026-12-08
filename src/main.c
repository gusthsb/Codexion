/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gustde-s <gustde-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:58:45 by gustde-s          #+#    #+#             */
/*   Updated: 2026/12/08 16:58:46 by gustde-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	join_coders(t_sim *sim, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
}

static int	run_simulation(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->cfg.num_coders)
	{
		if (pthread_create(&sim->coders[i].thread, NULL,
				coder_routine, &sim->coders[i]) != 0)
		{
			stop_simulation(sim);
			wake_all_dongles(sim);
			join_coders(sim, i);
			return (1);
		}
		i++;
	}
	if (pthread_create(&sim->monitor_thread, NULL, monitor_routine, sim) != 0)
	{
		stop_simulation(sim);
		wake_all_dongles(sim);
		join_coders(sim, sim->cfg.num_coders);
		return (1);
	}
	pthread_join(sim->monitor_thread, NULL);
	join_coders(sim, sim->cfg.num_coders);
	return (0);
}

int	main(int argc, char **argv)
{
	t_config	cfg;
	t_sim		sim;
	int			status;

	if (parse_args(argc, argv, &cfg) != 0)
		return (1);
	if (cfg.compiles_required == 0)
		return (0);
	if (init_sim(&sim, &cfg) != 0)
		return (1);
	status = run_simulation(&sim);
	cleanup_sim(&sim);
	return (status);
}
