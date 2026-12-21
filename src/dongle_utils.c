/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:13:37 by habretag          #+#    #+#             */
/*   Updated: 2026/12/18 16:13:51 by habretag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	push_requests(t_coder *c, t_dongle *a, t_dongle *b)
{
	t_request	req;

	pthread_mutex_lock(&c->sim->state_lock);
	if (c->compiles_done == 0 && c->id % 2 == 1)
		req.seq = c->id;
	else if (c->compiles_done == 0)
		req.seq = c->sim->config->nb_coders + c->id;
	else
		req.seq = c->sim->next_seq++;
	pthread_mutex_unlock(&c->sim->state_lock);
	req.coder_id = c->id;
	req.priority = req.seq;
	if (c->sim->config->scheduler == EDF)
		req.priority = c->last_compile_start + c->sim->config->tt_burnout;
	pthread_mutex_lock(&a->lock);
	heap_push(&a->queue, req);
	pthread_mutex_unlock(&a->lock);
	pthread_mutex_lock(&b->lock);
	heap_push(&b->queue, req);
	pthread_mutex_unlock(&b->lock);
}

static int	can_take(t_coder *c, t_dongle *a, t_dongle *b, long long *wake)
{
	long long	cool;

	*wake = 0;
	if (a->taken || b->taken)
		return (0);
	if (heap_top_id(&a->queue) != c->id || heap_top_id(&b->queue) != c->id)
		return (0);
	cool = a->cntdwn_until;
	if (b->cntdwn_until > cool)
		cool = b->cntdwn_until;
	if (now_ms() < cool)
	{
		*wake = cool;
		return (0);
	}
	return (1);
}

static int	try_take(t_coder *c, t_dongle *a, t_dongle *b, long long *wake)
{
	int	ok;

	pthread_mutex_lock(&a->lock);
	pthread_mutex_lock(&b->lock);
	ok = can_take(c, a, b, wake);
	if (ok)
	{
		heap_pop(&a->queue);
		heap_pop(&b->queue);
		a->taken = 1;
		b->taken = 1;
	}
	pthread_mutex_unlock(&b->lock);
	pthread_mutex_unlock(&a->lock);
	return (ok);
}

int	take_dongles(t_coder *c, int d1, int d2)
{
	t_dongle	*a;
	t_dongle	*b;
	long long	wake;

	a = &c->sim->dongles[d1];
	b = &c->sim->dongles[d2];
	push_requests(c, a, b);
	while (!sim_stopped(c->sim))
	{
		if (try_take(c, a, b, &wake))
		{
			sim_log(c->sim, c->id, "has taken a dongle");
			sim_log(c->sim, c->id, "has taken a dongle");
			return (1);
		}
		event_wait(c, wake);
	}
	return (0);
}

void	release_dongles(t_coder *c, int d1, int d2)
{
	t_dongle	*d;
	int			i;

	i = 0;
	while (i < 2)
	{
		d = &c->sim->dongles[d1];
		if (i == 1)
			d = &c->sim->dongles[d2];
		pthread_mutex_lock(&d->lock);
		d->taken = 0;
		d->cntdwn_until = now_ms() + c->sim->config->dgl_cntdwn;
		pthread_mutex_unlock(&d->lock);
		i++;
	}
	notify_dongle_users(c->sim, d1);
	notify_dongle_users(c->sim, d2);
}
