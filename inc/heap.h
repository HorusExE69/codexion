#ifndef HEAP_H
# define HEAP_H

# include "request.h"

typedef struct s_heap
{
	t_request	*items;
	int			size;
	int			capacity;
}	t_heap;

t_heap	*heap_create(int capacity);
void	heap_destroy(t_heap *h);
void	heap_push(t_heap *h, int coder_id, int dongle_id, long long priority);
t_request heap_pop(t_heap *h);
int		heap_empty(t_heap *h);

#endif