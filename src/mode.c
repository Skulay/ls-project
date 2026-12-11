/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mode.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehamad <alehamad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:11:13 by alehamad          #+#    #+#             */
/*   Updated: 2026/12/11 01:11:13 by alehamad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

static char	perm_char(mode_t mode, mode_t mask, char c)
{
	if (mode & mask)
		return (c);
	return ('-');
}

static char	special_char(mode_t mode, mode_t x_mask, mode_t spec_mask, char c)
{
	if (mode & spec_mask)
	{
		if (mode & x_mask)
			return (c);
		return (ft_toupper(c));
	}
	if (mode & x_mask)
		return ('x');
	return ('-');
}

static char	get_file_type(mode_t mode)
{
	if (S_ISREG(mode))
		return ('-');
	if (S_ISDIR(mode))
		return ('d');
	if (S_ISLNK(mode))
		return ('l');
	if (S_ISCHR(mode))
		return ('c');
	if (S_ISBLK(mode))
		return ('b');
	if (S_ISFIFO(mode))
		return ('p');
	if (S_ISSOCK(mode))
		return ('s');
	return ('?');
}

void	get_mode(mode_t mode, char *out)
{
	out[0] = get_file_type(mode);
	out[1] = perm_char(mode, S_IRUSR, 'r');
	out[2] = perm_char(mode, S_IWUSR, 'w');
	out[3] = special_char(mode, S_IXUSR, S_ISUID, 's');
	out[4] = perm_char(mode, S_IRGRP, 'r');
	out[5] = perm_char(mode, S_IWGRP, 'w');
	out[6] = special_char(mode, S_IXGRP, S_ISGID, 's');
	out[7] = perm_char(mode, S_IROTH, 'r');
	out[8] = perm_char(mode, S_IWOTH, 'w');
	out[9] = special_char(mode, S_IXOTH, S_ISVTX, 't');
	out[10] = '\0';
}
