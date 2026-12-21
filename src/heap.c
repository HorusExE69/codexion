/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:13:33 by habretag          #+#    #+#             */
/*   Updated: 2026/12/18 16:13:34 by habretag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap.h"
#include "include.h"

int	heap_init(t_heap *h, int capacity)
{
	h->items = malloc(sizeof(t_request) * capacity);
	if (!h->items)
		return (0);
	h->size = 0;
	h->capacity = capacity;
	return (1);
}

void	heap_destroy(t_heap *h)
{
	free(h->items);
	h->items = NULL;
	h->size = 0;
}

int	heap_push(t_heap *h, t_request req)
{
	int	i;

	if (h->size >= h->capacity)
		return (0);
	i = h->size++;
	h->items[i] = req;
	while (i > 0 && heap_before(&h->items[i], &h->items[(i - 1) / 2]))
	{
		heap_swap(&h->items[i], &h->items[(i - 1) / 2]);
		i = (i - 1) / 2;
	}
	return (1);
}

t_request	heap_pop(t_heap *h)
{
	t_request	top;

	top = h->items[0];
	h->size--;
	h->items[0] = h->items[h->size];
	heap_sift_down(h, 0);
	return (top);
}

int	heap_top_id(t_heap *h)
{
	if (h->size == 0)
		return (-1);
	return (h->items[0].coder_id);
}
