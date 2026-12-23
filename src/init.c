/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:13:28 by habretag          #+#    #+#             */
/*   Updated: 2026/12/18 16:13:29 by habretag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	init_locks(t_sim *sim)
{
	if (pthread_mutex_init(&sim->log_lock, NULL))
		return (0);
	if (pthread_mutex_init(&sim->state_lock, NULL))
	{
		pthread_mutex_destroy(&sim->log_lock);
		return (0);
	}
	return (1);
}

/* Capacite 2 par file : un dongle n'a que 2 voisins. */
static int	init_dongles(t_sim *sim)
{
	int	i;

	sim->dongles = malloc(sizeof(t_dongle) * sim->config->nb_coders);
	if (!sim->dongles)
		return (0);
	i = -1;
	while (++i < sim->config->nb_coders)
	{
		if (!heap_init(&sim->dongles[i].queue, 2))
		{
			free_dongles(sim, i);
			return (0);
		}
		if (pthread_mutex_init(&sim->dongles[i].lock, NULL))
		{
			heap_destroy(&sim->dongles[i].queue);
			free_dongles(sim, i);
			return (0);
		}
		sim->dongles[i].taken = 0;
		sim->dongles[i].cntdwn_until = 0;
	}
	return (1);
}

static int	init_coders(t_sim *sim)
{
	t_coder	*c;
	int		i;

	sim->coders = malloc(sizeof(t_coder) * sim->config->nb_coders);
	if (!sim->coders)
		return (0);
	i = -1;
	while (++i < sim->config->nb_coders)
	{
		c = &sim->coders[i];
		c->sim = sim;
		c->id = i + 1;
		c->compiles_done = 0;
		c->last_compile_start = 0;
		c->left_dongle = i;
		c->right_dongle = (i + 1) % sim->config->nb_coders;
		if (!init_event(c))
		{
			free_coders(sim, i);
			return (0);
		}
	}
	return (1);
}

t_sim	*init_sim(t_data *config)
{
	t_sim	*sim;

	sim = malloc(sizeof(t_sim));
	if (!sim)
		return (NULL);
	sim->config = config;
	sim->stop = 0;
	sim->started = 0;
	sim->next_seq = 2LL * config->nb_coders + 1;
	sim->start_time = now_ms();
	sim->dongles = NULL;
	sim->coders = NULL;
	if (!init_locks(sim))
	{
		free(sim);
		return (NULL);
	}
	if (!init_dongles(sim) || !init_coders(sim))
	{
		destroy_sim(sim);
		return (NULL);
	}
	return (sim);
}
