/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:14:12 by habretag          #+#    #+#             */
/*   Updated: 2026/12/18 16:14:13 by habretag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEAP_H
# define HEAP_H

# include "request.h"

typedef struct s_heap
{
	t_request	*items;
	int			size;
	int			capacity;
}	t_heap;

int			heap_init(t_heap *h, int capacity);
void		heap_destroy(t_heap *h);
int			heap_push(t_heap *h, t_request req);
t_request	heap_pop(t_heap *h);
int			heap_top_id(t_heap *h);

int			heap_before(t_request *a, t_request *b);
void		heap_swap(t_request *a, t_request *b);
void		heap_sift_down(t_heap *h, int i);

#endif
