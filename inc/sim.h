/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:14:06 by habretag          #+#    #+#             */
/*   Updated: 2026/12/18 16:14:07 by habretag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIM_H
# define SIM_H
# include "include.h"
# include "data.h"
# include "dongle.h"
# include "coder.h"

typedef struct s_sim
{
	t_data			*config;
	t_coder			*coders;
	t_dongle		*dongles;
	pthread_mutex_t	log_lock;
	pthread_mutex_t	state_lock;
	int				stop;
	int				started;
	long long		next_seq;
	long long		start_time;
}	t_sim;

#endif
