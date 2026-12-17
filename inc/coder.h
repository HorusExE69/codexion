#ifndef CODER_H
# define CODER_H
# include "include.h"

typedef struct s_sim t_sim;

typedef enum e_State
{
	STATE_WAITING,
	STATE_COMPILING,
	STATE_DEBUGGING,
	STATE_REFACTORING,
	STATE_BURNED,
	STATE_FINISHED
}	t_state;

typedef struct s_coder
{
	t_sim		*sim;
	int			id;
	pthread_t	thread;
	t_state		state;
	int			compiles_done;
	long long	last_compile_start;
	int			left_dongle;
	int			right_dongle; 
}	t_coder;

#endif