/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:13:58 by habretag          #+#    #+#             */
/*   Updated: 2026/12/18 16:13:59 by habretag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* Attend que main ait cree tous les threads (ou demande l'arret). */
static void	wait_start(t_coder *c)
{
	int	go;

	while (1)
	{
		pthread_mutex_lock(&c->sim->state_lock);
		go = c->sim->started || c->sim->stop;
		pthread_mutex_unlock(&c->sim->state_lock);
		if (go)
			return ;
		event_wait(c, 0);
	}
}

/* 1 seul coder = 1 seul dongle : il ne peut jamais compiler. */
static void	*lone_coder(t_coder *c)
{
	t_dongle	*d;

	d = &c->sim->dongles[0];
	pthread_mutex_lock(&d->lock);
	d->taken = 1;
	pthread_mutex_unlock(&d->lock);
	sim_log(c->sim, c->id, "has taken a dongle");
	while (!sim_stopped(c->sim))
		event_wait(c, 0);
	return (NULL);
}

/*
** "is debugging" est affiche AVANT de rendre les dongles : sinon un voisin
** pourrait afficher "is compiling" avant, et le log semblerait montrer
** deux voisins qui compilent en meme temps.
*/
static int	compile_once(t_coder *c, int d1, int d2)
{
	t_sim	*sim;

	sim = c->sim;
	if (!take_dongles(c, d1, d2))
		return (0);
	pthread_mutex_lock(&sim->state_lock);
	c->last_compile_start = now_ms();
	pthread_mutex_unlock(&sim->state_lock);
	sim_log(sim, c->id, "is compiling");
	smart_sleep(c, sim->config->tt_compil);
	sim_log(sim, c->id, "is debugging");
	release_dongles(c, d1, d2);
	pthread_mutex_lock(&sim->state_lock);
	c->compiles_done++;
	pthread_mutex_unlock(&sim->state_lock);
	return (1);
}

void	*coder_routine(void *arg)
{
	t_coder	*c;
	int		d1;
	int		d2;

	c = (t_coder *)arg;
	wait_start(c);
	if (c->sim->config->nb_coders == 1)
		return (lone_coder(c));
	d1 = c->left_dongle;
	d2 = c->right_dongle;
	if (d1 > d2)
	{
		d1 = c->right_dongle;
		d2 = c->left_dongle;
	}
	while (!sim_stopped(c->sim))
	{
		if (!compile_once(c, d1, d2))
			break ;
		smart_sleep(c, c->sim->config->tt_debug);
		sim_log(c->sim, c->id, "is refactoring");
		smart_sleep(c, c->sim->config->tt_refactor);
	}
	return (NULL);
}
