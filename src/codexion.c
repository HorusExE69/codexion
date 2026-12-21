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

static void	run_threads(t_sim *sim)
{
	pthread_t	mon;
	int			i;

	pthread_create(&mon, NULL, monitor_routine, sim);
	i = 0;
	while (i < sim->config->nb_coders)
	{
		pthread_create(&sim->coders[i].thread, NULL, coder_routine,
			&sim->coders[i]);
		i++;
	}
	i = 0;
	while (i < sim->config->nb_coders)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
	pthread_join(mon, NULL);
}

int	main(int ac, char **av)
{
	t_data	*data;
	t_sim	*sim;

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
	run_threads(sim);
	destroy_sim(sim);
	free(data);
	return (0);
}
