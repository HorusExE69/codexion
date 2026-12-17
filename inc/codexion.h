/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 14:06:24 by habretag          #+#    #+#             */
/*   Updated: 2026/12/17 15:48:13 by habretag         ###   ########.fr       */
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

// Dongle
int			take_dongle(t_sim *sim, int id, t_dongle *dgl);
void		release_dongle(t_sim *sim, t_dongle *dgl);

// Sim
t_sim		*init_sim(t_data *config);
void		*coder_routine(void *arg);
void		sim_log(t_sim *sim, int id, char *msg);
long long	now_ms(void);
void		*monitor_routine(void *arg);

#endif