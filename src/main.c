/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehamad <alehamad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:11:15 by alehamad          #+#    #+#             */
/*   Updated: 2026/12/11 01:11:15 by alehamad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

static int	get_operands(int ac, char **av, char **ops)
{
	int	i;
	int	n;
	int	after_dd;

	i = 1;
	n = 0;
	after_dd = 0;
	while (i < ac)
	{
		if (!after_dd && ft_strcmp(av[i], "--") == 0)
			after_dd = 1;
		else if (after_dd || !is_opt(av[i]))
			ops[n++] = av[i];
		i++;
	}
	if (n == 0)
		ops[n++] = ".";
	return (n);
}

static int	worst_status(int status, int ret)
{
	if (ret == -1)
		return (2);
	if (ret == 1 && status == 0)
		return (1);
	return (status);
}

int	main(int ac, char **av)
{
	t_opts	opts;
	char	**ops;
	int		n;
	int		status;
	int		i;

	opts = new_opts();
	if (parse_opts(ac, av, &opts) == -1)
		return (2);
	ops = malloc(sizeof(char *) * ac);
	if (!ops)
		return (2);
	n = get_operands(ac, av, ops);
	status = 0;
	i = 0;
	while (i < n)
	{
		status = worst_status(status, list_dir(ops[i], &opts, i == 0));
		i++;
	}
	free(ops);
	return (status);
}
