#include "ls.h"

int	qsort_comp_time(const void *a, const void *b)
{
	const t_file	*fa = (const t_file *)a;
	const t_file	*fb = (const t_file *)b;

	if (fa->st.st_mtim.tv_sec != fb->st.st_mtim.tv_sec)
		return (fb->st.st_mtim.tv_sec > fa->st.st_mtim.tv_sec ? 1 : -1);
	if (fa->st.st_mtim.tv_nsec != fb->st.st_mtim.tv_nsec)
		return (fb->st.st_mtim.tv_nsec > fa->st.st_mtim.tv_nsec ? 1 : -1);
	return (ft_strcmp(fa->name, fb->name));
}

int	qsort_comp(const void *a, const void *b)
{
	return (ft_strcmp(((const t_file *)a)->name, ((const t_file *)b)->name));
}

char *join_path(const char *dir, const char *name)
{
	size_t	len;
	size_t	dlen;
	char	*res;

	dlen = ft_strlen(dir);
	len = dlen + ft_strlen(name) + 2;
	res = malloc(sizeof(char) * len);
	if (!res)
		return (NULL);
	ft_strlcpy(res, dir, len);
	if (dlen > 0 && dir[dlen - 1] != '/')
		ft_strlcat(res, "/", len);
	ft_strlcat(res, name, len);
	return (res);
}

static char	perm_char(mode_t mode, mode_t mask, char c)
{
	if (mode & mask)
		return (c);
	return ('-');
}

void	get_perms(mode_t mode, char *out)
{
	out[0] = perm_char(mode, S_IRUSR, 'r');
	out[1] = perm_char(mode, S_IWUSR, 'w');
	out[2] = perm_char(mode, S_IXUSR, 'x');
	out[3] = perm_char(mode, S_IRGRP, 'r');
	out[4] = perm_char(mode, S_IWGRP, 'w');
	out[5] = perm_char(mode, S_IXGRP, 'x');
	out[6] = perm_char(mode, S_IROTH, 'r');
	out[7] = perm_char(mode, S_IWOTH, 'w');
	out[8] = perm_char(mode, S_IXOTH, 'x');
	out[9] = '\0';
}

char	get_file_type(mode_t mode)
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