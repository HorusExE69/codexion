#ifndef HEAP_H
# define HEAP_H
# include "request.h"

typedef struct s_heap
{
	t_request	*items;
	int			size;
	int			capacity;
}	t_heap;

#endif