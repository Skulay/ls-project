/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehamad <alehamad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:11:20 by alehamad          #+#    #+#             */
/*   Updated: 2026/12/11 01:11:20 by alehamad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

char	*join_path(const char *dir, const char *name)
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
