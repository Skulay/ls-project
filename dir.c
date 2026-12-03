#include "ls.h"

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

static void files_recurse(t_files *v, t_opts *opts)
{
	size_t	i;
	size_t	idx;

	i = 0;
	while (i < v->len)
	{
		if (opts->r)
			idx = v->len - 1 - i;
		else
			idx = i;
		if (S_ISDIR(v->data[idx].st.st_mode) && ft_strcmp(v->data[idx].name, ".") != 0 && ft_strcmp(v->data[idx].name, "..") != 0)
			list_dir(v->data[idx].path, opts, 0);
		i++;
	}
}

int	list_dir(char *path, t_opts *opts, int first)
{
	DIR				*dir;
	const struct dirent	*entry;
	t_files			v;

	dir = opendir(path);
	if (!dir)
	{
		err_open_dir(path);
		return (-1);
	}
	if (opts->R)
	{
		if (!first)
			ft_printf("\n");
		ft_printf("%s:\n", path);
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
	files_print(&v, opts->r);
	if (opts->R)
		files_recurse(&v, opts);
	files_free(&v);
	return (0);
}
