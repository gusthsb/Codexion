#include "codexion.h"

void	log_status(t_sim *sim, int coder_id, const char *msg)
{
	pthread_mutex_lock(&sim->log_mutex);
	if (!is_sim_stopped(sim))
		printf("%ld %d %s\n", get_elapsed_ms(sim), coder_id, msg);
	pthread_mutex_unlock(&sim->log_mutex);
}

void	log_burnout(t_sim *sim, int coder_id)
{
	pthread_mutex_lock(&sim->log_mutex);
	if (!is_sim_stopped(sim))
	{
		stop_simulation(sim);
		printf("%ld %d burned out\n", get_elapsed_ms(sim), coder_id);
	}
	pthread_mutex_unlock(&sim->log_mutex);
}
