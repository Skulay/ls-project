/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehamad <alehamad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:11:08 by alehamad          #+#    #+#             */
/*   Updated: 2026/12/11 01:11:08 by alehamad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

void	invalid_opt(char c)
{
	ft_putstr_fd("ft_ls: invalid option -- '", 2);
	ft_putchar_fd(c, 2);
	ft_putendl_fd("'", 2);
	ft_putendl_fd("Try 'ft_ls --help' for more information.", 2);
}

void	err_access(char *name)
{
	int	code;

	code = errno;
	fflush(stdout);
	ft_putstr_fd("ft_ls: cannot access '", 2);
	ft_putstr_fd(name, 2);
	ft_putstr_fd("': ", 2);
	ft_putendl_fd(strerror(code), 2);
}

void	err_open_dir(char *path)
{
	int	code;

	code = errno;
	fflush(stdout);
	ft_putstr_fd("ft_ls: cannot open directory '", 2);
	ft_putstr_fd(path, 2);
	ft_putstr_fd("': ", 2);
	ft_putendl_fd(strerror(code), 2);
}
