/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dir.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehamad <alehamad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:11:03 by alehamad          #+#    #+#             */
/*   Updated: 2026/12/11 01:11:03 by alehamad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

static int	add_entry_file(t_files *v, const char *dir, const char *name)
{
	t_file	f;

	f.name = ft_strdup(name);
	if (!f.name)
		return (-1);
	f.path = join_path(dir, name);
	if (!f.path)
	{
		free(f.name);
		return (-1);
	}
	if (lstat(f.path, &f.st) == -1)
	{
		err_access(f.path);
		free(f.name);
		free(f.path);
		return (0);
	}
	if (files_push(v, f) == -1)
	{
		free(f.name);
		free(f.path);
		return (-1);
	}
	return (0);
}

static int	read_entries(DIR *dir, const char *path, t_opts *opts, t_files *v)
{
	const struct dirent	*entry;

	entry = readdir(dir);
	while (entry)
	{
		if (entry->d_name[0] != '.' || opts->a)
		{
			if (add_entry_file(v, path, entry->d_name) == -1)
				return (-1);
		}
		entry = readdir(dir);
	}
	return (0);
}

static int	is_subdir(const t_file *f)
{
	if (!S_ISDIR(f->st.st_mode))
		return (0);
	if (ft_strcmp(f->name, ".") == 0 || ft_strcmp(f->name, "..") == 0)
		return (0);
	return (1);
}

static int	files_recurse(t_files *v, t_opts *opts)
{
	size_t	i;
	size_t	idx;
	int		status;

	i = 0;
	status = 0;
	while (i < v->len)
	{
		if (opts->r)
			idx = v->len - 1 - i;
		else
			idx = i;
		if (is_subdir(&v->data[idx]))
		{
			if (list_dir(v->data[idx].path, opts, 0) != 0)
				status = 1;
		}
		i++;
	}
	return (status);
}

int	list_dir(char *path, t_opts *opts, int first)
{
	DIR		*dir;
	t_files	v;
	int		status;

	dir = opendir(path);
	if (!dir)
	{
		err_open_dir(path);
		return (-1);
	}
	if (opts->recurse && !first)
		printf("\n");
	if (opts->recurse)
		printf("%s:\n", path);
	files_init(&v);
	status = read_entries(dir, path, opts, &v);
	closedir(dir);
	if (status == 0)
		print_dir(&v, opts);
	if (status == 0 && opts->recurse)
		status = files_recurse(&v, opts);
	files_free(&v);
	return (status);
}
