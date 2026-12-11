/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehamad <alehamad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:11:25 by alehamad          #+#    #+#             */
/*   Updated: 2026/12/11 01:11:25 by alehamad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

static int	qsort_comp(const void *a, const void *b)
{
	return (ft_strcmp(((const t_file *)a)->name, ((const t_file *)b)->name));
}

static int	qsort_comp_time(const void *a, const void *b)
{
	const t_file	*fa = (const t_file *)a;
	const t_file	*fb = (const t_file *)b;

	if (fa->st.st_mtim.tv_sec != fb->st.st_mtim.tv_sec)
	{
		if (fb->st.st_mtim.tv_sec > fa->st.st_mtim.tv_sec)
			return (1);
		return (-1);
	}
	if (fa->st.st_mtim.tv_nsec != fb->st.st_mtim.tv_nsec)
	{
		if (fb->st.st_mtim.tv_nsec > fa->st.st_mtim.tv_nsec)
			return (1);
		return (-1);
	}
	return (ft_strcmp(fa->name, fb->name));
}

void	files_sort(t_files *v, const t_opts *opts)
{
	if (v->len < 2)
		return ;
	if (opts->t)
		qsort(v->data, v->len, sizeof(t_file), qsort_comp_time);
	else
		qsort(v->data, v->len, sizeof(t_file), qsort_comp);
}
