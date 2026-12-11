/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ls.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehamad <alehamad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:07:15 by alehamad          #+#    #+#             */
/*   Updated: 2026/12/11 01:07:15 by alehamad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_LS_H
# define FT_LS_H

# include <sys/types.h>
# include <sys/stat.h>
# include <sys/sysmacros.h>
# include <dirent.h>
# include <pwd.h> // getpwuid
# include <grp.h> // getgrgid
# include <time.h>
# include <errno.h>
# include <string.h>
# include <limits.h>
# include "libft.h"

typedef struct s_widths
{
	size_t	nlink;
	size_t	user;
	size_t	group;
	size_t	size;
	size_t	major;
	size_t	minor;
}	t_widths;

typedef struct s_opts
{
	int	l;
	int	recurse;
	int	a;
	int	r;
	int	t;
}	t_opts;

typedef struct s_file
{
	char		*name;
	char		*path;
	struct stat	st;
}	t_file;

typedef struct s_files
{
	t_file	*data;
	size_t	len;
	size_t	cap;
}	t_files;

// files.c
void			files_init(t_files *v);
int				files_push(t_files *v, t_file f);
void			files_free(t_files *v);

// sort.c
void			files_sort(t_files *v, const t_opts *opts);

// print.c
void			files_print(t_files *v, const t_opts *opts);
void			print_one(const t_file *f, const t_opts *op, const t_widths *w);
unsigned long	files_total(const t_files *v);
void			print_dir(t_files *v, const t_opts *opts);

// long.c
void			print_long(const t_file *f, const t_widths *w);

// widths.c
void			compute_widths(const t_files *v, t_widths *w);

// mode.c
void			get_mode(mode_t mode, char *out);

// opts.c
t_opts			new_opts(void);
int				is_opt(const char *arg);
int				set_opt(char c, t_opts *opts);
int				parse_opts(int ac, char **av, t_opts *opts);

// dir.c
int				list_dir(char *path, t_opts *opts, int first);

// path.c
char			*join_path(const char *dir, const char *name);

// error.c
void			invalid_opt(char c);
void			err_access(char *name);
void			err_open_dir(char *path);

#endif