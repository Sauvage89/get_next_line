/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lensauva <lensauva@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 23:40:59 by lensauva          #+#    #+#             */
/*   Updated: 2026/12/13 18:17:35 by lensauva         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>
#include "get_next_line_bonus.h"

static void	keep_next_line(t_strstatic *strstatic, t_stralloc *stralloc)
{
	long	len;
	char	*line;

	line = ft_memchr(stralloc->str, '\n', stralloc->len);
	if (line == 0)
		strstatic->len = 0;
	else
	{
		len = stralloc->len - ((size_t)line + 1 - (size_t)stralloc->str);
		if (len < 0)
		{
			strstatic->len = 0;
			return ;
		}
		ft_memcpy(strstatic->str, line + 1, len);
		strstatic->len = len;
	}
}

static char	*bufferalloc(t_stralloc *stralloc)
{
	char		*buffer;
	size_t		len;

	len = 0;
	while (len < stralloc->len && stralloc->str[len] != '\n')
		len++;
	if (len < stralloc->len)
		len++;
	buffer = (char *)malloc(sizeof(char) * (len + 1));
	if (buffer == NULL)
		return (NULL);
	ft_memcpy(buffer, stralloc->str, len);
	buffer[len] = 0;
	return (buffer);
}

static ssize_t	get_line(t_stralloc **stralloc, t_strstatic *strstatic, int fd)
{
	size_t		max;
	ssize_t		ret;

	max = 1024 + BUFFER_SIZE;
	stralloc_realloc(stralloc, &max);
	if (*stralloc == NULL || (*stralloc)->str == NULL)
		return (ERROR_MALLOC);
	ft_memcpy((*stralloc)->str, strstatic->str, strstatic->len);
	(*stralloc)->len = strstatic->len;
	ret = strstatic->len;
	while (*stralloc != NULL && (*stralloc)->str != NULL
		&& !ft_memchr((*stralloc)->str + (*stralloc)->len - ret, '\n', ret))
	{
		if ((*stralloc)->len + BUFFER_SIZE >= max)
			stralloc_realloc(stralloc, &max);
		ret = read(fd, (*stralloc)->str + (*stralloc)->len, BUFFER_SIZE);
		if (ret < 0)
			return (ERROR_READ);
		if (ret == 0)
			return (1);
		(*stralloc)->len += ret;
	}
	if (*stralloc == NULL)
		return (ERROR_MALLOC);
	return (1);
}

char	*get_next_line(int fd)
{
	static t_strstatic	strstatic[NB_MAX_FD];
	t_stralloc			*stralloc;
	char				*buffer;
	int					ret;

	if (fd < 0 || fd >= 1024)
		return (NULL);
	stralloc = NULL;
	ret = get_line(&stralloc, strstatic + fd, fd);
	if (ret < 0)
	{
		if (ret == ERROR_READ)
			strstatic[fd].len = 0;
		return (free_stralloc(&stralloc));
	}
	buffer = bufferalloc(stralloc);
	if (buffer != NULL)
		keep_next_line(strstatic + fd, stralloc);
	if (buffer != NULL && *buffer == 0)
	{
		free(buffer);
		buffer = NULL;
	}
	free_stralloc(&stralloc);
	return (buffer);
}
