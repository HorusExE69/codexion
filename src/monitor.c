/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:13:11 by habretag          #+#    #+#             */
/*   Updated: 2026/12/18 16:13:25 by habretag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	find_burnout(t_sim *sim)
{
	int			i;
	long long	since;

	i = 0;
	while (i < sim->config->nb_coders)
	{
		pthread_mutex_lock(&sim->state_lock);
		since = now_ms() - sim->coders[i].last_compile_start;
		pthread_mutex_unlock(&sim->state_lock);
		if (since > sim->config->tt_burnout)
			return (sim->coders[i].id);
		i++;
	}
	return (0);
}

static int	all_done(t_sim *sim)
{
	int	i;
	int	done;

	i = 0;
	done = 1;
	pthread_mutex_lock(&sim->state_lock);
	while (i < sim->config->nb_coders && done)
	{
		if (sim->coders[i].compiles_done < sim->config->nb_compil)
			done = 0;
		i++;
	}
	pthread_mutex_unlock(&sim->state_lock);
	return (done);
}

static void	declare_burnout(t_sim *sim, int id)
{
	pthread_mutex_lock(&sim->log_lock);
	pthread_mutex_lock(&sim->state_lock);
	sim->stop = 1;
	pthread_mutex_unlock(&sim->state_lock);
	printf("%lld %d burned out\n", now_ms() - sim->start_time, id);
	pthread_mutex_unlock(&sim->log_lock);
	wake_all_coders(sim);
}

static void	stop_sim(t_sim *sim)
{
	pthread_mutex_lock(&sim->state_lock);
	sim->stop = 1;
	pthread_mutex_unlock(&sim->state_lock);
	wake_all_coders(sim);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;
	int		id;

	sim = (t_sim *)arg;
	while (1)
	{
		id = find_burnout(sim);
		if (id)
		{
			declare_burnout(sim, id);
			return (NULL);
		}
		if (all_done(sim))
		{
			stop_sim(sim);
			return (NULL);
		}
		usleep(1000);
	}
}
