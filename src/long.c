/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   long.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehamad <alehamad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:11:13 by alehamad          #+#    #+#             */
/*   Updated: 2026/12/11 01:11:13 by alehamad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

static void	print_date(const struct timespec *ts)
{
	time_t	now;
	char	*s;

	now = time(NULL);
	s = ctime(&ts->tv_sec);
	if (now - ts->tv_sec > 15778476 || ts->tv_sec > now)
		printf("%.6s  %.4s ", s + 4, s + 20);
	else
		printf("%.6s %.5s ", s + 4, s + 11);
}

static void	print_grp_user(const t_file *f, const t_widths *w)
{
	const struct passwd	*pw;
	const struct group	*gr;

	pw = getpwuid(f->st.st_uid);
	gr = getgrgid(f->st.st_gid);
	if (pw)
		printf("%-*s ", (int)w->user, pw->pw_name);
	else
		printf("%-*u ", (int)w->user, f->st.st_uid);
	if (gr)
		printf("%-*s ", (int)w->group, gr->gr_name);
	else
		printf("%-*u ", (int)w->group, f->st.st_gid);
}

static void	if_link(const t_file *f)
{
	char	buf[PATH_MAX + 1];
	ssize_t	len;

	if (!S_ISLNK(f->st.st_mode))
		return ;
	len = readlink(f->path, buf, PATH_MAX);
	if (len == -1)
		return ;
	buf[len] = '\0';
	printf(" -> %s", buf);
}

static void	print_size(const t_file *f, const t_widths *w)
{
	if (S_ISCHR(f->st.st_mode) || S_ISBLK(f->st.st_mode))
	{
		printf("%*u, ", (int)(w->size - 2 - w->minor), major(f->st.st_rdev));
		printf("%*u ", (int)w->minor, minor(f->st.st_rdev));
	}
	else
		printf("%*lu ", (int)w->size, (unsigned long)f->st.st_size);
}

void	print_long(const t_file *f, const t_widths *w)
{
	char	mode[11];

	get_mode(f->st.st_mode, mode);
	printf("%s %*lu ", mode, (int)w->nlink, (unsigned long)f->st.st_nlink);
	print_grp_user(f, w);
	print_size(f, w);
	print_date(&f->st.st_mtim);
	printf("%s", f->name);
	if_link(f);
	printf("\n");
}
