#include "ls.h"

static int	get_operands(int ac, char **av, char **ops)
{
		int	n;
		int	after_dd;

		n = 0;
		after_dd = 0;
		for (int i = 1; i < ac; i++)
		{
				if (!after_dd && ft_strcmp(av[i], "--") == 0)
				{
						after_dd = 1;
						continue ;
				}
				if (!after_dd && is_opt(av[i]))
						continue ;
				ops[n++] = av[i];
		}
		if (n == 0)
				ops[n++] = ".";
		return (n);
}

int     main(int ac, char **av)
{
		t_opts	opts;
		char	**ops;
		int		n;
		int		status;
		int		ret;

		opts = new_opts();
		if (parse_opts(ac, av, &opts) == -1)
			return (2);
		ops = malloc(sizeof(char *) * ac);
		if (!ops)
			return (2);
		n = get_operands(ac, av, ops);
		status = 0;
		for (int i = 0; i < n; i++)
		{
			ret = list_dir(ops[i], &opts, i == 0);
			if (ret == -1)
				status = 2;
			else if (ret == 1 && status == 0)
				status = 1;
		}
		free(ops);
		return (status);
}