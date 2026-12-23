/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 14:06:24 by habretag          #+#    #+#             */
/*   Updated: 2026/12/18 16:14:19 by habretag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H
# include "data.h"
# include "sim.h"
# include "include.h"

// Parsing
t_data		*parser(int ac, char **av);
int			parse_to_int(char *arg);
t_scheduler	parse_scheduler(char *arg);

// Dongles
void		queue_request(t_coder *c, long long seq);
void		queue_first_requests(t_sim *sim);
int			take_dongles(t_coder *c, int d1, int d2);
void		release_dongles(t_coder *c, int d1, int d2);

// Event (reveil des coders)
int			init_event(t_coder *c);
void		event_wait(t_coder *c, long long until);
void		event_notify(t_coder *c);
void		notify_dongle_users(t_sim *sim, int i);
void		wake_all_coders(t_sim *sim);

// Init / cleanup
t_sim		*init_sim(t_data *config);
void		destroy_sim(t_sim *sim);
void		free_dongles(t_sim *sim, int count);
void		free_coders(t_sim *sim, int count);

// Temps / logs / etat
long long	now_ms(void);
int			sim_stopped(t_sim *sim);
void		sim_request_stop(t_sim *sim);
void		sim_log(t_sim *sim, int id, char *msg);
void		smart_sleep(t_coder *c, long long ms);

// Threads
void		*coder_routine(void *arg);
void		*monitor_routine(void *arg);

#endif
