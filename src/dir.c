#include "ft_ls.h"

static int	add_entry_file(t_files *v, const char *dir, const char *name)
{
	t_file f;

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
		if (S_ISDIR(v->data[idx].st.st_mode) && ft_strcmp(v->data[idx].name, ".") != 0 && ft_strcmp(v->data[idx].name, "..") != 0)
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
	DIR				*dir;
	const struct dirent	*entry;
	t_files			v;
	int				status;

	dir = opendir(path);
	if (!dir)
	{
		err_open_dir(path);
		return (-1);
	}
	if (opts->R)
	{
		if (!first)
			printf("\n");
		printf("%s:\n", path);
	}
	files_init(&v);
	entry = readdir(dir);
	while (entry)
	{
		if (entry->d_name[0] != '.' || opts->a)
		{
			if (add_entry_file(&v, path, entry->d_name) == -1)
			{
				closedir(dir);
				files_free(&v);
				return (-1);
			}
		}
		entry = readdir(dir);
	}
	closedir(dir);
	files_sort(&v, opts);
	if (opts->l)
		printf("total %lu\n", files_total(&v));
	files_print(&v, opts);
	status = 0;
	if (opts->R)
		status = files_recurse(&v, opts);
	files_free(&v);
	return (status);
}