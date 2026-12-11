/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   files.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehamad <alehamad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:11:11 by alehamad          #+#    #+#             */
/*   Updated: 2026/12/11 01:11:11 by alehamad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

void	files_init(t_files *v)
{
	if (!v)
		return ;
	v->data = NULL;
	v->len = 0;
	v->cap = 0;
}

int	files_push(t_files *v, t_file f)
{
	t_file	*tmp;
	size_t	new_cap;

	if (!v)
		return (-1);
	if (v->len == v->cap)
	{
		if (v->cap == 0)
			new_cap = 16;
		else
			new_cap = v->cap * 2;
		tmp = realloc(v->data, new_cap * sizeof(t_file));
		if (!tmp)
			return (-1);
		v->data = tmp;
		v->cap = new_cap;
	}
	v->data[v->len] = f;
	v->len++;
	return (0);
}

void	files_free(t_files *v)
{
	size_t	i;

	if (!v)
		return ;
	i = 0;
	while (i < v->len)
	{
		free(v->data[i].name);
		free(v->data[i].path);
		i++;
	}
	if (v->data)
		free(v->data);
	v->data = NULL;
	v->len = 0;
	v->cap = 0;
}
