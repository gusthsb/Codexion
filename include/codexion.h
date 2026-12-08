/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gustde-s <gustde-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:58:06 by gustde-s          #+#    #+#             */
/*   Updated: 2026/12/08 16:58:07 by gustde-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <time.h>
# include <unistd.h>

typedef enum e_policy
{
	POLICY_FIFO = 0,
	POLICY_EDF = 1
}	t_policy;

typedef struct s_config
{
	int			num_coders;
	long		time_to_burnout;
	long		time_to_compile;
	long		time_to_debug;
	long		time_to_refactor;
	int			compiles_required;
	long		dongle_cooldown;
	t_policy	scheduler;
}	t_config;

typedef struct s_request
{
	int				coder_id;
	long			deadline;
	unsigned long	arrival_order;
}	t_request;

typedef struct s_heap
{
	t_request	*items;
	t_policy	scheduler;
	int			capacity;
	int			size;
}	t_heap;

typedef struct s_dongle
{
	int				id;
	int				in_use;
	long			cooldown_until;
	unsigned long	next_order;
	t_heap			queue;
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
}	t_dongle;

typedef struct s_sim	t_sim;

typedef struct s_coder
{
	int				id;
	int				compile_count;
	long			last_compile_start;
	pthread_t		thread;
	pthread_mutex_t	state_mutex;
	t_dongle		*left_dongle;
	t_dongle		*right_dongle;
	t_sim			*sim;
}	t_coder;

struct s_sim
{
	t_config		cfg;
	long			start_time_ms;
	int				stop;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	log_mutex;
	t_dongle		*dongles;
	t_coder			*coders;
	int				dongles_init;
	int				coders_init;
	pthread_t		monitor_thread;
};

int		parse_args(int argc, char **argv, t_config *cfg);

int		init_sim(t_sim *sim, const t_config *cfg);

void	cleanup_sim(t_sim *sim);

long	get_time_ms(void);
long	get_elapsed_ms(t_sim *sim);
void	precise_sleep_ms(t_sim *sim, long duration_ms);
void	ms_to_timespec(long abs_ms, struct timespec *ts);

void	log_status(t_sim *sim, int coder_id, const char *msg);
void	log_burnout(t_sim *sim, int coder_id);

int		has_higher_priority(t_request a, t_request b, t_policy policy);
int		heap_init(t_heap *heap, int capacity, t_policy scheduler);
void	heap_destroy(t_heap *heap);
int		heap_peek(const t_heap *heap, t_request *out);
int		heap_push(t_heap *heap, t_request req);
int		heap_pop(t_heap *heap, t_request *out);

long	get_coder_deadline(t_coder *coder);
int		is_dongle_ready(t_dongle *dongle, int coder_id, long now);
void	wait_on_dongle(t_dongle *wait_d, t_dongle *drop_d, int id, long now);
int		acquire_dongle(t_coder *coder, t_dongle *dongle);
void	release_dongle(t_coder *coder, t_dongle *dongle);
int		acquire_both_dongles(t_coder *coder);
void	release_both_dongles(t_coder *coder);

void	*coder_routine(void *arg);

int		is_sim_stopped(t_sim *sim);
void	stop_simulation(t_sim *sim);
void	wake_all_dongles(t_sim *sim);
void	*monitor_routine(void *arg);

#endif
