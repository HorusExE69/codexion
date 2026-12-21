/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:14:14 by habretag          #+#    #+#             */
/*   Updated: 2026/12/18 16:14:15 by habretag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DONGLE_H
# define DONGLE_H
# include "include.h"
# include "heap.h"

typedef struct s_dongle
{
	pthread_mutex_t	lock;
	int				taken;
	long long		cntdwn_until;
	t_heap			queue;
}	t_dongle;

#endif
