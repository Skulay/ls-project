#include "ls.h"

void	files_init(t_files *v)
{
	if (!v)
		return ;
	v->data = NULL;
	v->len = 0;
	v->cap = 0;
}

int		files_push(t_files *v, t_file f)
{
	t_file *tmp;

	if (!v)
		return (-1);
	if (v->len == v->cap)
	{
		size_t	new_cap;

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
	if (!v)
		return ;
	for (size_t i = 0; i < v->len; i++)
	{
		free(v->data[i].name);
		free(v->data[i].path);
	}
	if (v->data)
		free(v->data);
	v->data = NULL;
	v->len = 0;
	v->cap = 0;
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

void	files_sort(t_files *v, const t_opts *opts)
{
	if (v->len < 2)
		return ;
	if (opts->t)
		qsort(v->data, v->len, sizeof(t_file), qsort_comp_time);
	else
		qsort(v->data, v->len, sizeof(t_file), qsort_comp);
}

