#ifndef CODER_H
# define CODER_H
# include "include.h"

typedef enum e_State
{
	STATE_WAITING,
	STATE_COMPILING,
	STATE_DEBUGGING,
	STATE_REFACTORING,
	STATE_BURNED
}	t_state;

typedef struct s_coder
{
	int			id;
	pthread_t	thread;
	t_state		state;
	int			compiles_done;
	long long	last_compile_start;
	int			left_dongle;
	int			right_dongle; 
}	t_coder;

#endif