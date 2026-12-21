/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: habretag <habretag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:13:22 by habretag          #+#    #+#             */
/*   Updated: 2026/12/18 16:15:01 by habretag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	just_some_if(int i, t_data *res, char **av)
{
	int	nb;

	if (i == 8)
	{
		res->scheduler = parse_scheduler(av[i]);
		if (res->scheduler == BAD)
			return (0);
		return (1);
	}
	nb = parse_to_int(av[i]);
	if (nb < 0)
		return (0);
	if (i == 1)
		res->nb_coders = nb;
	if (i == 2)
		res->tt_burnout = nb;
	if (i == 3)
		res->tt_compil = nb;
	if (i == 4)
		res->tt_debug = nb;
	if (i == 5)
		res->tt_refactor = nb;
	if (i == 6)
		res->nb_compil = nb;
	if (i == 7)
		res->dgl_cntdwn = nb;
	return (1);
}

t_data	*parser(int ac, char **av)
{
	int		i;
	t_data	*res;

	res = malloc(sizeof(t_data));
	if (!res)
		return (NULL);
	if (ac != 9)
		return (NULL);
	i = 1;
	while (i < ac)
	{
		if (!just_some_if(i, res, av))
			return (NULL);
		i++;
	}
	return (res);
}
