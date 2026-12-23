/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:13:28 by habretag          #+#    #+#             */
/*   Updated: 2026/12/18 16:13:29 by habretag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	free_dongles(t_sim *sim, int count)
{
	while (--count >= 0)
	{
		pthread_mutex_destroy(&sim->dongles[count].lock);
		heap_destroy(&sim->dongles[count].queue);
	}
	free(sim->dongles);
	sim->dongles = NULL;
}

void	free_coders(t_sim *sim, int count)
{
	while (--count >= 0)
	{
		pthread_mutex_destroy(&sim->coders[count].ev_lock);
		pthread_cond_destroy(&sim->coders[count].ev_cond);
	}
	free(sim->coders);
	sim->coders = NULL;
}

void	destroy_sim(t_sim *sim)
{
	if (sim->dongles)
		free_dongles(sim, sim->config->nb_coders);
	if (sim->coders)
		free_coders(sim, sim->config->nb_coders);
	pthread_mutex_destroy(&sim->log_lock);
	pthread_mutex_destroy(&sim->state_lock);
	free(sim);
}
