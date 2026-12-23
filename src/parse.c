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

static int	*field_at(t_data *res, int i)
{
	int	*fields[7];

	fields[0] = &res->nb_coders;
	fields[1] = &res->tt_burnout;
	fields[2] = &res->tt_compil;
	fields[3] = &res->tt_debug;
	fields[4] = &res->tt_refactor;
	fields[5] = &res->nb_compil;
	fields[6] = &res->dgl_cntdwn;
	return (fields[i - 1]);
}

static int	parse_arg(int i, t_data *res, char *arg)
{
	int	nb;

	if (i == 8)
	{
		res->scheduler = parse_scheduler(arg);
		return (res->scheduler != BAD);
	}
	nb = parse_to_int(arg);
	if (nb < 0 || (i == 1 && nb == 0))
		return (0);
	*field_at(res, i) = nb;
	return (1);
}

t_data	*parser(int ac, char **av)
{
	int		i;
	t_data	*res;

	if (ac != 9)
		return (NULL);
	res = malloc(sizeof(t_data));
	if (!res)
		return (NULL);
	i = 1;
	while (i < ac)
	{
		if (!parse_arg(i, res, av[i]))
		{
			free(res);
			return (NULL);
		}
		i++;
	}
	return (res);
}
