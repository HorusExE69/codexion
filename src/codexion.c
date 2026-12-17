#include "codexion.h"

int	main(int ac, char **av)
{
	t_data		*data;
	t_sim		*sim;
	pthread_t	mon;
	int			i;

	data = parser(ac, av);
	if (!data)
	{
		__builtin_printf("Error: invalid arguments\n");
		return (1);
	}
	sim = init_sim(data);
	if (!sim)
	{
		__builtin_printf("Error: simulation init failed\n");
		free(data);
		return(1);
	}
	pthread_create(&mon, NULL, monitor_routine, sim);
	i = 0;
	while (i < data->nb_coders)
	{
		pthread_create(&sim->coders[i].thread, NULL, coder_routine, &sim->coders[i]);
		i++;
	}
	i = 0;
	while (i < data->nb_coders)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
	pthread_join(mon, NULL);
	i = 0;
	while (i < data->nb_coders)
	{
		pthread_mutex_destroy(&sim->dongles[i].lock);
		i++;
	}
	pthread_mutex_destroy(&sim->log_lock);
	pthread_mutex_destroy(&sim->finish_lock);
	free(sim->dongles);
	free(sim->coders);
	free(sim);
	free(data);
	return (0);
}