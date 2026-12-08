#include "ft_ls.h"

t_opts	new_opts(void)
{
	t_opts	opts;

	opts.l = 0;
	opts.R = 0;
	opts.a = 0;
	opts.r = 0;
	opts.t = 0;
	return (opts);
}

int	set_opt(char c, t_opts *opts)
{
	switch (c)
	{
		case 'l': opts->l = 1; break;
		case 'R': opts->R = 1; break;
		case 'a': opts->a = 1; break;
		case 'r': opts->r = 1; break;
		case 't': opts->t = 1; break;
		default:  return (-1);
	}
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

int		parse_opts(int ac, char **av, t_opts *opts)
{
	for (int i = 1; i < ac; i++)
	{
		if (ft_strcmp(av[i], "--") == 0)
			break ;
		if (is_opt(av[i]))
		{
			for (int j = 1; av[i][j]; j++)
			{
				if (set_opt(av[i][j], opts) == -1)
				{
					invalid_opt(av[i][j]);
					return (-1);
				}
			}
		}
	}
	return (0);
}