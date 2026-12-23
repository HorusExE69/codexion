/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:13:55 by habretag          #+#    #+#             */
/*   Updated: 2026/12/18 16:13:56 by habretag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* Renvoie le nombre de coders vraiment crees (s'arrete au 1er echec). */
static int	create_coders(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->config->nb_coders)
	{
		if (pthread_create(&sim->coders[i].thread, NULL, coder_routine,
				&sim->coders[i]))
			break ;
		i++;
	}
	return (i);
}

/*
** Depart commun : le chrono demarre une fois tous les threads crees,
** et les premieres demandes sont deja dans les files.
** Si un pthread_create a echoue, on ouvre quand meme la porte mais avec
** stop = 1, pour que les coders deja crees sortent tout de suite.
** nb_compiles = 0 : rien a faire, on s'arrete avant le premier log.
*/
static void	open_gate(t_sim *sim, int all_created)
{
	int	i;

	pthread_mutex_lock(&sim->state_lock);
	sim->start_time = now_ms();
	i = -1;
	while (++i < sim->config->nb_coders)
		sim->coders[i].last_compile_start = sim->start_time;
	if (!all_created || sim->config->nb_compil == 0)
		sim->stop = 1;
	pthread_mutex_unlock(&sim->state_lock);
	if (all_created)
		queue_first_requests(sim);
	pthread_mutex_lock(&sim->state_lock);
	sim->started = 1;
	pthread_mutex_unlock(&sim->state_lock);
	wake_all_coders(sim);
}

/* On ne joint que les threads qui existent vraiment. */
static int	run_threads(t_sim *sim)
{
	pthread_t	mon;
	int			created;
	int			mon_ok;
	int			i;

	created = create_coders(sim);
	open_gate(sim, created == sim->config->nb_coders);
	mon_ok = 0;
	if (created == sim->config->nb_coders)
		mon_ok = !pthread_create(&mon, NULL, monitor_routine, sim);
	if (!mon_ok)
		sim_request_stop(sim);
	i = 0;
	while (i < created)
		pthread_join(sim->coders[i++].thread, NULL);
	if (mon_ok)
		pthread_join(mon, NULL);
	return (mon_ok);
}

int	main(int ac, char **av)
{
	t_data	*data;
	t_sim	*sim;
	int		ok;

	data = parser(ac, av);
	if (!data)
	{
		fprintf(stderr, "Error: invalid arguments\n");
		return (1);
	}
	sim = init_sim(data);
	if (!sim)
	{
		fprintf(stderr, "Error: simulation init failed\n");
		free(data);
		return (1);
	}
	ok = run_threads(sim);
	destroy_sim(sim);
	free(data);
	if (!ok)
		fprintf(stderr, "Error: thread creation failed\n");
	return (!ok);
}
