/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   queue.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:13:28 by habretag          #+#    #+#             */
/*   Updated: 2026/12/18 16:13:29 by habretag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** Met la meme demande dans la file des 2 dongles du coder.
** fifo : priorite = seq (ordre d'arrivee)
** edf  : priorite = deadline, seq ne sert qu'a departager
*/
void	queue_request(t_coder *c, long long seq)
{
	t_request	req;
	t_dongle	*a;
	t_dongle	*b;

	a = &c->sim->dongles[c->left_dongle];
	b = &c->sim->dongles[c->right_dongle];
	req.coder_id = c->id;
	req.seq = seq;
	req.priority = seq;
	if (c->sim->config->scheduler == EDF)
		req.priority = c->last_compile_start + c->sim->config->tt_burnout;
	pthread_mutex_lock(&a->lock);
	heap_push(&a->queue, req);
	pthread_mutex_unlock(&a->lock);
	pthread_mutex_lock(&b->lock);
	heap_push(&b->queue, req);
	pthread_mutex_unlock(&b->lock);
}

/*
** Premieres demandes, posees par main AVANT le depart, pour que l'ordre
** ne depende pas de quel thread demarre en premier : impairs (seq = id)
** puis pairs (seq = n + id). Les demandes suivantes prennent next_seq,
** qui demarre a 2n + 1.
*/
void	queue_first_requests(t_sim *sim)
{
	int	i;
	int	id;
	int	n;

	n = sim->config->nb_coders;
	if (n < 2)
		return ;
	i = -1;
	while (++i < n)
	{
		id = sim->coders[i].id;
		if (id % 2 == 1)
			queue_request(&sim->coders[i], id);
		else
			queue_request(&sim->coders[i], n + id);
	}
}
