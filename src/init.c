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

static void	free_dongles(t_sim *sim, int count)
{
	while (--count >= 0)
	{
		pthread_mutex_destroy(&sim->dongles[count].lock);
		heap_destroy(&sim->dongles[count].queue);
	}
	free(sim->dongles);
	sim->dongles = NULL;
}

static int	init_dongles(t_sim *sim)
{
	int	i;

	sim->dongles = malloc(sizeof(t_dongle) * sim->config->nb_coders);
	if (!sim->dongles)
		return (0);
	i = 0;
	while (i < sim->config->nb_coders)
	{
		if (!heap_init(&sim->dongles[i].queue, 2))
		{
			free_dongles(sim, i);
			return (0);
		}
		pthread_mutex_init(&sim->dongles[i].lock, NULL);
		sim->dongles[i].taken = 0;
		sim->dongles[i].cntdwn_until = 0;
		i++;
	}
	return (1);
}

static int	init_coders(t_sim *sim)
{
	int	i;
	int	n;

	n = sim->config->nb_coders;
	sim->coders = malloc(sizeof(t_coder) * n);
	if (!sim->coders)
		return (0);
	i = 0;
	while (i < n)
	{
		sim->coders[i].sim = sim;
		sim->coders[i].id = i + 1;
		sim->coders[i].compiles_done = 0;
		sim->coders[i].last_compile_start = sim->start_time;
		sim->coders[i].left_dongle = i;
		sim->coders[i].right_dongle = (i + 1) % n;
		sim->coders[i].ev_flag = 0;
		pthread_mutex_init(&sim->coders[i].ev_lock, NULL);
		pthread_cond_init(&sim->coders[i].ev_cond, NULL);
		i++;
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
	sim->next_seq = 2 * config->nb_coders + 1;
	sim->dongles = NULL;
	sim->coders = NULL;
	pthread_mutex_init(&sim->log_lock, NULL);
	pthread_mutex_init(&sim->state_lock, NULL);
	sim->start_time = now_ms();
	if (!init_dongles(sim) || !init_coders(sim))
	{
		destroy_sim(sim);
		return (NULL);
	}
	return (sim);
}

void	destroy_sim(t_sim *sim)
{
	int	i;

	if (sim->dongles)
		free_dongles(sim, sim->config->nb_coders);
	i = 0;
	while (sim->coders && i < sim->config->nb_coders)
	{
		pthread_mutex_destroy(&sim->coders[i].ev_lock);
		pthread_cond_destroy(&sim->coders[i].ev_cond);
		i++;
	}
	free(sim->coders);
	pthread_mutex_destroy(&sim->log_lock);
	pthread_mutex_destroy(&sim->state_lock);
	free(sim);
}
