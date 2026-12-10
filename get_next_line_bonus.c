/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lensauva <lensauva@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:28:36 by lensauva          #+#    #+#             */
/*   Updated: 2026/12/07 18:32:43 by lensauva         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"
#include <stdlib.h>
#include <unistd.h>

static void	*ft_memadd(void *src, size_t len_src, size_t len_add)
{
	char	*dst;
	size_t	i;

	i = 0;
	dst = (char *)malloc(sizeof(char) * (len_src + len_add + 1));
	if (dst == NULL)
		return (NULL);
	while (i < len_src)
	{
		dst[i] = ((char *)src)[i];
		i++;
	}
	free(src);
	ft_bzero(dst + len_src, len_add);
	return ((void *)dst);
}

static void	*ft_memchr(void *ptr, size_t len_ptr, char c)
{
	size_t	i;

	i = 0;
	while (i < len_ptr)
	{
		if (((char *)ptr)[i] == c)
			return ((char *)ptr + i);
		i++;
	}
	return (NULL);
}

static size_t	ft_strlen(char *s)
{
	size_t	i;

	i = 0;
	while (s != 0 && s[i])
		i++;
	return (i);
}

static ssize_t	get_line(char *buffer, size_t len_buffer,
		char **buffer_line, int fd)
{
	ssize_t	ret;
	ssize_t	ret_tmp;
	size_t	i;

	i = 0;
	ret = len_buffer;
	*buffer_line = ft_strndup(buffer, len_buffer, BUFFER_SIZE + 1);
	while (*buffer_line != 0 && !ft_memchr(*buffer_line, ret, '\n'))
	{
		ret_tmp = read(fd, *buffer_line + len_buffer + (BUFFER_SIZE * i),
				BUFFER_SIZE - len_buffer);
		if (ret_tmp == 0)
			return (ft_strlen(*buffer_line));
		if (ret_tmp < 0)
			return (-1);
		ret += ret_tmp;
		if (ft_memchr(*buffer_line, ret, '\n')
			|| ret_tmp < BUFFER_SIZE - (ssize_t)len_buffer)
			break ;
		len_buffer = 0;
		*buffer_line = ft_memadd(*buffer_line, BUFFER_SIZE * ++i, BUFFER_SIZE);
	}
	if (*buffer_line == NULL)
		return (ERROR_MALLOC);
	return (ret);
}

char	*get_next_line(int fd)
{
	static t_memfile	keep_line[NB_FD_MAX];
	char				*buffer;
	ssize_t				len_buffer;

	buffer = 0;
	len_buffer = get_line(keep_line[fd].buffer,
			keep_line[fd].len, &buffer, fd);
	if (len_buffer != ERROR_MALLOC && len_buffer <= 0)
		free(buffer);
	if (len_buffer <= 0)
		return (NULL);
	if (!ft_memchr(buffer, len_buffer, '\n'))
	{
		buffer[keep_line[fd].len + len_buffer] = 0;
		ft_reset_memfile(keep_line + fd);
		return (ft_strndup_free(buffer, ft_strlen(buffer)));
	}
	keep_line[fd].len = (size_t)len_buffer - ((size_t)ft_memchr(buffer,
				len_buffer, '\n') - (size_t)buffer) - 1;
	ft_memcpy(keep_line[fd].buffer, ft_memchr(buffer, len_buffer, '\n')
		+ 1, keep_line[fd].len);
	buffer[(size_t)ft_memchr(buffer, len_buffer, '\n')
		- (size_t)buffer + 1] = 0;
	return (ft_strndup_free(buffer, ft_strlen(buffer)));
}
