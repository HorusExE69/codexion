#ifndef DONGLE_H
# define DONGLE_H
# include "include.h"

typedef struct s_dongle
{
	pthread_mutex_t	lock;
	int				is_available;
	long long		cntdwn_until;
	int				owner;
}	t_dongle;

#endif
