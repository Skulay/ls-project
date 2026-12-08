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