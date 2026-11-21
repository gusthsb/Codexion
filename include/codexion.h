#ifndef CODEXION_H
# define CODEXION_H

# include <errno.h>
# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <time.h>
# include <unistd.h>

typedef enum e_sched
{
	POLICY_FIFO = 0,
	POLICY_EDF = 1
}	t_sched;

typedef struct s_config
{
	int		num_coders;
	long	time_to_burnout;
	long	time_to_compile;
	long	time_to_debug;
	long	time_to_refactor;
	int		compiles_required;
	long	dongle_cooldown;
	t_sched	scheduler;
}	t_config;

typedef struct s_request
{
	int				coder_id;
	long			deadline;
	unsigned long	seq;
}	t_request;

typedef struct s_heap
{
	t_request	*items;
	int			size;
	int			capacity;
	t_sched		scheduler;
}	t_heap;

typedef struct s_dongle
{
	int				id;
	int				in_use;
	long			available_at;
	unsigned long	next_seq;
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
	pthread_t		monitor_thread;
};

/* parse.c */
int		parse_args(int argc, char **argv, t_config *cfg);

/* init.c */
int		init_sim(t_sim *sim, const t_config *cfg);

/* cleanup.c */
void	cleanup_sim(t_sim *sim);

/* time.c */
long	get_time_ms(void);
long	elapsed_ms(t_sim *sim);
void	precise_sleep_ms(t_sim *sim, long duration_ms);

/* log.c */
void	log_status(t_sim *sim, int coder_id, const char *msg);
void	log_burnout(t_sim *sim, int coder_id);

/* heap.c */
int		heap_init(t_heap *heap, int capacity, t_sched scheduler);
void	heap_destroy(t_heap *heap);
int		heap_push(t_heap *heap, t_request req);
int		heap_pop(t_heap *heap, t_request *out);
int		heap_peek(const t_heap *heap, t_request *out);

/* dongle.c */
int		acquire_dongle(t_coder *coder, t_dongle *dongle);
void	release_dongle(t_coder *coder, t_dongle *dongle);
int		acquire_both_dongles(t_coder *coder);
void	release_both_dongles(t_coder *coder);

/* coder.c */
void	*coder_routine(void *arg);

/* monitor.c */
int		sim_stopped(t_sim *sim);
void	set_sim_stop(t_sim *sim);
void	*monitor_routine(void *arg);

#endif
