/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   widths.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehamad <alehamad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:11:13 by alehamad          #+#    #+#             */
/*   Updated: 2026/12/11 01:11:13 by alehamad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

static size_t	num_len(unsigned long n)
{
	size_t	len;

	len = 1;
	while (n >= 10)
	{
		n /= 10;
		len++;
	}
	return (len);
}

static size_t	user_len(uid_t uid)
{
	const struct passwd	*pw;

	pw = getpwuid(uid);
	if (pw)
		return (ft_strlen(pw->pw_name));
	return (num_len(uid));
}

static size_t	group_len(gid_t gid)
{
	const struct group	*gr;

	gr = getgrgid(gid);
	if (gr)
		return (ft_strlen(gr->gr_name));
	return (num_len(gid));
}

static void	max_update(size_t *max, size_t len)
{
	if (len > *max)
		*max = len;
}

void	compute_widths(const t_files *v, t_widths *w)
{
	size_t	i;

	ft_bzero(w, sizeof(t_widths));
	i = 0;
	while (i < v->len)
	{
		max_update(&w->nlink, num_len(v->data[i].st.st_nlink));
		max_update(&w->size, num_len(v->data[i].st.st_size));
		max_update(&w->user, user_len(v->data[i].st.st_uid));
		max_update(&w->group, group_len(v->data[i].st.st_gid));
		i++;
	}
}
