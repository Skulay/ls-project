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

void	files_print_lopts(t_files *v)
{
	char	perms[10];
	size_t		i;

	i = 0;
	while (i < v->len)
	{
		ft_printf("%c", get_file_type(v->data[i].st.st_mode));
		get_perms(v->data[i].st.st_mode, perms);
		ft_printf("%s \n", perms);
		i++;
	}
}

void	files_print(t_files *v, const t_opts *opts)
{
	size_t	i;

	if (opts->l)
		files_print_lopts(v);
	else
	{
		if (opts->r)
		{
			i = v->len;
			while (i > 0)
			{
				i--;
				ft_printf("%s\n", v->data[i].name);
			}
		}
		else
		{
			i = 0;
			while (i < v->len)
			{
				ft_printf("%s\n", v->data[i].name);
				i++;
			}
		}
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

