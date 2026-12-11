/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   opts.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehamad <alehamad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:11:18 by alehamad          #+#    #+#             */
/*   Updated: 2026/12/11 01:11:18 by alehamad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

t_opts	new_opts(void)
{
	t_opts	opts;

	opts.l = 0;
	opts.recurse = 0;
	opts.a = 0;
	opts.r = 0;
	opts.t = 0;
	return (opts);
}

int	set_opt(char c, t_opts *opts)
{
	if (c == 'l')
		opts->l = 1;
	else if (c == 'R')
		opts->recurse = 1;
	else if (c == 'a')
		opts->a = 1;
	else if (c == 'r')
		opts->r = 1;
	else if (c == 't')
		opts->t = 1;
	else
		return (-1);
	return (0);
}

int	is_opt(const char *arg)
{
	if (arg[0] != '-')
		return (0);
	if (!arg[1])
		return (0);
	if (arg[1] == '-' && !arg[2])
		return (0);
	return (1);
}

int	parse_opts(int ac, char **av, t_opts *opts)
{
	int	i;
	int	j;

	i = 1;
	while (i < ac)
	{
		if (ft_strcmp(av[i], "--") == 0)
			break ;
		if (is_opt(av[i]))
		{
			j = 1;
			while (av[i][j])
			{
				if (set_opt(av[i][j], opts) == -1)
				{
					invalid_opt(av[i][j]);
					return (-1);
				}
				j++;
			}
		}
		i++;
	}
	return (0);
}
