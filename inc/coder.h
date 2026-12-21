/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:13:14 by habretag          #+#    #+#             */
/*   Updated: 2026/12/18 16:13:15 by habretag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODER_H
# define CODER_H
# include "include.h"

typedef struct s_sim	t_sim;

typedef struct s_coder
{
	t_sim			*sim;
	int				id;
	pthread_t		thread;
	int				compiles_done;
	long long		last_compile_start;
	int				left_dongle;
	int				right_dongle;
	pthread_mutex_t	ev_lock;
	pthread_cond_t	ev_cond;
	int				ev_flag;
}	t_coder;

#endif
