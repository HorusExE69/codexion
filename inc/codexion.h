/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 14:06:24 by habretag          #+#    #+#             */
/*   Updated: 2026/12/15 16:54:12 by habretag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H
# include "data.h"
# include "include.h"

// Parsing
t_data		*parser(int ac, char **av);
int			parse_to_int(char *arg);
t_scheduler	parse_scheduler(char *arg);

#endif