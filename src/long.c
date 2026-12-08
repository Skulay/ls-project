#include "ft_ls.h"

static size_t	num_len(unsigned long n)
{
	size_t	len;

	len = 1;
	while (n >= 10)
	{
		n /= 10;
		len++;
	}
	return (len);
}

static size_t	id_len(const char *name, unsigned long id)
{
	if (name)
		return (ft_strlen(name));
	return (num_len(id));
}

static void	max_update(size_t *max, size_t len)
{
	if (len > *max)
		*max = len;
}

void	compute_widths(const t_files *v, t_widths *w)
{
	const struct passwd	*pw;
	const struct group	*gr;
	size_t				i;

	ft_bzero(w, sizeof(t_widths));
	i = 0;
	while (i < v->len)
	{
		pw = getpwuid(v->data[i].st.st_uid);
		gr = getgrgid(v->data[i].st.st_gid);
		max_update(&w->nlink, num_len(v->data[i].st.st_nlink));
		max_update(&w->size, num_len(v->data[i].st.st_size));
		max_update(&w->user, id_len(pw ? pw->pw_name : NULL, v->data[i].st.st_uid));
		max_update(&w->group, id_len(gr ? gr->gr_name : NULL, v->data[i].st.st_gid));
		i++;
	}
}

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

static char	perm_char(mode_t mode, mode_t mask, char c)
{
	if (mode & mask)
		return (c);
	return ('-');
}

static char	special_char(mode_t mode, mode_t x_mask, mode_t special_mask, char c)
{
	if (mode & special_mask)
	{
		if (mode & x_mask)
			return (c);
		return (ft_toupper(c));
	}
	if (mode & x_mask)
		return ('x');
	return ('-');
}

static void	get_perms(mode_t mode, char *out)
{
	out[0] = perm_char(mode, S_IRUSR, 'r');
	out[1] = perm_char(mode, S_IWUSR, 'w');
	out[2] = special_char(mode, S_IXUSR, S_ISUID, 's');
	out[3] = perm_char(mode, S_IRGRP, 'r');
	out[4] = perm_char(mode, S_IWGRP, 'w');
	out[5] = special_char(mode, S_IXGRP, S_ISGID, 's');
	out[6] = perm_char(mode, S_IROTH, 'r');
	out[7] = perm_char(mode, S_IWOTH, 'w');
	out[8] = special_char(mode, S_IXOTH, S_ISVTX, 't');
	out[9] = '\0';
}

static char	get_file_type(mode_t mode)
{
	switch (mode & S_IFMT)
	{
		case S_IFREG: return ('-');
		case S_IFDIR: return ('d');
		case S_IFLNK: return ('l');
		case S_IFCHR: return ('c');
		case S_IFBLK: return ('b');
		case S_IFIFO: return ('p');
		case S_IFSOCK: return ('s');
		default: return ('?');
	}
}

static void if_link(const t_file *f)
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

void	print_long(const t_file *f, const t_widths *w)
{
	char	perms[10];

	get_perms(f->st.st_mode, perms);
	printf("%c%s %*lu ", get_file_type(f->st.st_mode), perms, (int)w->nlink, (unsigned long)f->st.st_nlink);
	print_grp_user(f, w);
	printf("%*lu ", (int)w->size, (unsigned long)f->st.st_size);
	print_date(&f->st.st_mtim);
	printf("%s", f->name);
	if_link(f);
	printf("\n");
}

unsigned long	files_total(const t_files *v)
{
	unsigned long	blocks;
	size_t			i;

	blocks = 0;
	i = 0;
	while (i < v->len)
	{
		blocks += (unsigned long)v->data[i].st.st_blocks;
		i++;
	}
	return ((blocks + 1) / 2);
}
