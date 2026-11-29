#include "codexion.h"

int	is_sim_stopped(t_sim *sim)
{
	int	stopped;

	pthread_mutex_lock(&sim->stop_mutex);
	stopped = sim->stop;
	pthread_mutex_unlock(&sim->stop_mutex);
	return (stopped);
}

void	set_sim_stop(t_sim *sim)
{
	pthread_mutex_lock(&sim->stop_mutex);
	sim->stop = 1;
	pthread_mutex_unlock(&sim->stop_mutex);
}

void	wake_all_dongles(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->dongles_init)
	{
		pthread_mutex_lock(&sim->dongles[i].mutex);
		pthread_cond_broadcast(&sim->dongles[i].cond);
		pthread_mutex_unlock(&sim->dongles[i].mutex);
		i++;
	}
}

static int	check_coder_state(t_sim *sim, int i, long now, int *all_done)
{
	long	last;
	int		count;

	pthread_mutex_lock(&sim->coders[i].state_mutex);
	last = sim->coders[i].last_compile_start;
	count = sim->coders[i].compile_count;
	pthread_mutex_unlock(&sim->coders[i].state_mutex);
	if (now - last >= sim->cfg.time_to_burnout)
	{
		log_burnout(sim, sim->coders[i].id);
		wake_all_dongles(sim);
		return (1);
	}
	if (count < sim->cfg.compiles_required)
		*all_done = 0;
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;
	long	now;
	int		i;
	int		all_done;

	sim = (t_sim *)arg;
	while (!is_sim_stopped(sim))
	{
		all_done = 1;
		now = get_time_ms();
		i = 0;
		while (i < sim->cfg.num_coders)
		{
			if (check_coder_state(sim, i, now, &all_done) != 0)
				return (NULL);
			i++;
		}
		if (all_done)
		{
			set_sim_stop(sim);
			wake_all_dongles(sim);
			break ;
		}
		usleep(500);
	}
	return (NULL);
}
