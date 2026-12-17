#ifndef SIM_H
# define SIM_H
# include "include.h"
# include "data.h"
# include "dongle.h"
# include "coder.h"

typedef struct s_sim
{
	t_data			*config;
	t_coder			*coders;
	t_dongle		*dongles;
	pthread_mutex_t	log_lock;	
	pthread_mutex_t finish_lock;
	volatile int	stop;
	long long		start_time;
	int				coders_finished;
}	t_sim;

#endif