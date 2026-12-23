/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:13:35 by habretag          #+#    #+#             */
/*   Updated: 2026/12/18 16:13:36 by habretag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_event(t_coder *c)
{
	c->ev_flag = 0;
	if (pthread_mutex_init(&c->ev_lock, NULL))
		return (0);
	if (pthread_cond_init(&c->ev_cond, NULL))
	{
		pthread_mutex_destroy(&c->ev_lock);
		return (0);
	}
	return (1);
}

void	event_wait(t_coder *c, long long until)
{
	struct timespec	ts;

	pthread_mutex_lock(&c->ev_lock);
	if (!c->ev_flag)
	{
		if (until > 0)
		{
			ts.tv_sec = until / 1000;
			ts.tv_nsec = (until % 1000) * 1000000;
			pthread_cond_timedwait(&c->ev_cond, &c->ev_lock, &ts);
		}
		else
			pthread_cond_wait(&c->ev_cond, &c->ev_lock);
	}
	c->ev_flag = 0;
	pthread_mutex_unlock(&c->ev_lock);
}

void	event_notify(t_coder *c)
{
	pthread_mutex_lock(&c->ev_lock);
	c->ev_flag = 1;
	pthread_cond_signal(&c->ev_cond);
	pthread_mutex_unlock(&c->ev_lock);
}

void	notify_dongle_users(t_sim *sim, int i)
{
	int	n;

	n = sim->config->nb_coders;
	event_notify(&sim->coders[i]);
	event_notify(&sim->coders[(i - 1 + n) % n]);
}

void	wake_all_coders(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->config->nb_coders)
	{
		event_notify(&sim->coders[i]);
		i++;
	}
}
