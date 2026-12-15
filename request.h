#ifndef REQUEST_H
# define REQUEST_H

typedef struct s_request
{
	int			coder_id;
	int			dongle_id;
	long long	priority;
}	t_request;

#endif