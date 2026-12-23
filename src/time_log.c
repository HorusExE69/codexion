/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_log.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:13:18 by habretag          #+#    #+#             */
/*   Updated: 2026/12/18 16:13:19 by habretag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long long	now_ms(void)
{
	struct timespec	ts;

	clock_gettime(CLOCK_REALTIME, &ts);
	return ((ts.tv_sec * 1000LL) + (ts.tv_nsec / 1000000LL));
}

int	sim_stopped(t_sim *sim)
{
	int	stop;

	pthread_mutex_lock(&sim->state_lock);
	stop = sim->stop;
	pthread_mutex_unlock(&sim->state_lock);
	return (stop);
}

void	sim_log(t_sim *sim, int id, char *msg)
{
	pthread_mutex_lock(&sim->log_lock);
	if (!sim_stopped(sim))
		printf("%lld %d %s\n", now_ms() - sim->start_time, id, msg);
	pthread_mutex_unlock(&sim->log_lock);
}

void	smart_sleep(t_coder *c, long long ms)
{
	long long	end;

	end = now_ms() + ms;
	while (!sim_stopped(c->sim) && now_ms() < end)
		event_wait(c, end);
}

/* Arret de la simu (fin normale ou erreur) : stop = 1 et on reveille tout. */
void	sim_request_stop(t_sim *sim)
{
	pthread_mutex_lock(&sim->state_lock);
	sim->stop = 1;
	pthread_mutex_unlock(&sim->state_lock);
	wake_all_coders(sim);
}
