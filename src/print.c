/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehamad <alehamad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:11:22 by alehamad          #+#    #+#             */
/*   Updated: 2026/12/11 01:11:22 by alehamad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

void	print_one(const t_file *f, const t_opts *opts, const t_widths *w)
{
	if (opts->l)
		print_long(f, w);
	else
		printf("%s\n", f->name);
}

void	files_print(t_files *v, const t_opts *opts)
{
	size_t		i;
	size_t		idx;
	t_widths	w;

	if (opts->l)
		compute_widths(v, &w);
	i = 0;
	while (i < v->len)
	{
		if (opts->r)
			idx = v->len - 1 - i;
		else
			idx = i;
		print_one(&v->data[idx], opts, &w);
		i++;
	}
}

unsigned long	files_total(const t_files *v)
{
	unsigned long	blocks;
	size_t			i;

	blocks = 0;
	i = 0;
	while (i < v->len)
	{
		blocks += (unsigned long)v->data[i].st.st_blocks;
		i++;
	}
	return ((blocks + 1) / 2);
}

void	print_dir(t_files *v, const t_opts *opts)
{
	files_sort(v, opts);
	if (opts->l)
		printf("total %lu\n", files_total(v));
	files_print(v, opts);
}
