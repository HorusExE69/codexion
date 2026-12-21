/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   request.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:14:04 by habretag          #+#    #+#             */
/*   Updated: 2026/12/18 16:14:05 by habretag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef REQUEST_H
# define REQUEST_H

typedef struct s_request
{
	int			coder_id;
	long long	seq;
	long long	priority;
}	t_request;

#endif
