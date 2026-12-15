/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lensauva <lensauva@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 05:15:08 by lensauva          #+#    #+#             */
/*   Updated: 2026/12/15 08:57:33 by lensauva         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"
#include <stdlib.h>
#include <unistd.h>

static void	keep_next_line(char *buffer_static, char *buffer_read)
{
	char	*next_line;

	next_line = ft_strchr(buffer_read, '\n');
	if (next_line == NULL)
	{
		buffer_static[0] = 0;
		return ;
	}
	next_line++;
	ft_memcpy(buffer_static, next_line, ft_strlen(next_line));
	buffer_static[ft_strlen(next_line)] = 0;
}

static char	*resize_line(char *buffer)
{
	char	*buffer_return;
	char	*next_line;
	size_t	len;

	next_line = ft_strchr(buffer, '\n');
	if (next_line == NULL)
		len = ft_strlen(buffer);
	else
		len = (size_t)next_line + 1 - (size_t)buffer;
	if (len == 0)
		return (NULL);
	buffer_return = malloc(sizeof(char) * (len + 1));
	if (buffer_return == NULL)
		return (NULL);
	ft_memcpy(buffer_return, buffer, len);
	buffer_return[len] = 0;
	return (buffer_return);
}

static int	get_line_read(char **buffer_read, size_t max, size_t len, int fd)
{
	ssize_t	ret;

	ret = 0;
	while (*buffer_read != NULL)
	{
		if (len + BUFFER_SIZE >= max)
			if (realloc_buffer(buffer_read, &max) < 0)
				return (ERROR_MALLOC);
		ret = read(fd, *buffer_read + len, BUFFER_SIZE);
		if (ret < 0)
			return (ERROR_READ);
		if (ret == 0)
			return (1);
		len += ret;
		(*buffer_read)[len] = 0;
		if (ft_strchr(*buffer_read + len - ret, '\n') != NULL)
			break ;
	}
	if (*buffer_read == NULL)
		return (ERROR_MALLOC);
	return (1);
}

static int	get_line(char **buffer_read, char *buffer_static, int fd)
{
	size_t	max;
	size_t	len;

	max = BASE_ALLOC + BUFFER_SIZE + 1;
	*buffer_read = malloc(sizeof(char) * (max + 1));
	if (*buffer_read == NULL)
		return (ERROR_MALLOC);
	len = ft_strlen(buffer_static);
	ft_memcpy(*buffer_read, buffer_static, len);
	(*buffer_read)[len] = 0;
	if (ft_strchr(*buffer_read, '\n') != NULL)
		return (1);
	return (get_line_read(buffer_read, max, len, fd));
}

char	*get_next_line(int fd)
{
	static char	buffer_static[FD_MAX][BUFFER_SIZE + 1];
	char		*buffer_return;
	char		*buffer_read;
	int			ret;

	if (fd < 0 || fd >= FD_MAX)
		return (NULL);
	buffer_read = NULL;
	ret = get_line(&buffer_read, buffer_static[fd], fd);
	if (ret < 0)
	{
		if (ret == ERROR_READ)
			buffer_static[fd][0] = 0;
		free(buffer_read);
		return (NULL);
	}
	buffer_return = resize_line(buffer_read);
	keep_next_line(buffer_static[fd], buffer_read);
	free(buffer_read);
	return (buffer_return);
}
