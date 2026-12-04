#ifndef LS_H
#define LS_H

#include <sys/types.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <dirent.h>
#include <pwd.h> // getpwuid
#include <grp.h> // getgrgid
#include <time.h>
#include <errno.h>
#include <string.h>
#include "libft/libft.h"

typedef struct s_widths
{
	size_t	nlink;
	size_t	user;
	size_t	group;
	size_t	size;
}	t_widths;

typedef struct s_opts
{
	int	l;
	int	R;
	int a;
	int r;
	int t;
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

// files
void	files_init(t_files *v);
int		files_push(t_files *v, t_file f);
void	files_free(t_files *v);
void	files_sort(t_files *v, const t_opts *opts);
void	files_print(t_files *v, const t_opts *opts);

//opts
t_opts	new_opts(void);
int		is_opt(const char *arg);
int		set_opt(char c, t_opts *opts);
int		parse_opts(int ac, char **av, t_opts *opts);

// error
void	invalid_opt(char c);
void	err_access(char *name);
void	err_open_dir(char *path);

// utils
char	*join_path(const char *dir, const char *name);
int		qsort_comp_time(const void *a, const void *b);
int		qsort_comp(const void *a, const void *b);
void	get_perms(mode_t mode, char *out);
char	get_file_type(mode_t mode);

//print
void	print_one(const t_file *f, const t_opts *opts, const t_widths *w);
void	compute_widths(const t_files *v, t_widths *w);

// dir
int		list_dir(char *path, t_opts *opts, int first);

#endif