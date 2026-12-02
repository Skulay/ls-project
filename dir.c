#include "ls.h"

static int	add_entry_file(t_files *v, char *dir, char *name)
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

int	list_dir(char *path, t_opts *opts)
{
	DIR				*dir;
	struct dirent	*entry;
	t_files			v;

	dir = opendir(path);
	if (!dir)
	{
		err_open_dir(path);
		return (-1);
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
	if (opts->r)
		for (size_t i = v.len - 1; i > 0; i--)
			ft_printf("%s\n", v.data[i].name);
	else
		for (size_t i = 0; i < v.len; i++)
			ft_printf("%s\n", v.data[i].name);
	files_free(&v);
	return (0);
}
