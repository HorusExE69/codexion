/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:13:20 by habretag          #+#    #+#             */
/*   Updated: 2026/12/18 16:15:32 by habretag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** Entier positif strict : un '+' optionnel puis au moins un chiffre,
** rien d'autre. Renvoie -1 si invalide ou si ca depasse INT_MAX.
*/
int	parse_to_int(char *arg)
{
	long	res;
	int		i;

	i = 0;
	if (arg[i] == '+')
		i++;
	if (!arg[i])
		return (-1);
	res = 0;
	while (arg[i])
	{
		if (arg[i] < '0' || arg[i] > '9')
			return (-1);
		res = res * 10 + (arg[i] - '0');
		if (res > INT_MAX)
			return (-1);
		i++;
	}
	return ((int)res);
}

t_scheduler	parse_scheduler(char *arg)
{
	if (!strcmp(arg, "fifo"))
		return (FIFO);
	if (!strcmp(arg, "edf"))
		return (EDF);
	return (BAD);
}
