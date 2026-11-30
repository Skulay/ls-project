#include "ls.h"

void	invalid_opt(char c)
{
	ft_putstr_fd("ft_ls: invalid option -- '", 2);
	ft_putchar_fd(c, 2);
	ft_putstr_fd("'\n", 2);
	ft_putstr_fd("Try 'ft_ls --help' for more information.\n", 2);
}