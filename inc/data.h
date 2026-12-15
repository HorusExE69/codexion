/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   data.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 13:27:25 by habretag          #+#    #+#             */
/*   Updated: 2026/12/15 15:06:42 by habretag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DATA_H
# define DATA_H

typedef enum e_SchedulerType
{
	FIFO,
	EDF,
	BAD
}	t_scheduler;

typedef struct s_data
{
	int			nb_coders;
	int			tt_burnout;
	int			tt_compil;
	int			tt_debug;
	int			tt_refactor;
	int			nb_compil;
	int			dgl_cntdwn;
	t_scheduler	scheduler;
}	t_data;

#endif