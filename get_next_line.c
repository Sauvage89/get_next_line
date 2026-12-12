/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lensauva <lensauva@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 23:40:59 by lensauva          #+#    #+#             */
/*   Updated: 2026/12/12 19:33:02 by lensauva         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>
#include "get_next_line.h"

static char	*keep_line(char **buffer_before)
{
	char	*buffer;
	char	*buffer_next_line;
	size_t	i;

	i = 0;
	while ((*buffer_before)[i])
		i++;
	buffer_next_line = ft_memchr(*buffer_before, '\n', i);
	if (!buffer_next_line)
		return (*buffer_before);
	i = (unsigned long)buffer_next_line + 1 - (unsigned long)*buffer_before;
	buffer = (char *)malloc(sizeof(char) * (i + 1));
	if (buffer == NULL)
	{
		free(*buffer_before);
		return (NULL);
	}
	ft_memcpy(buffer, *buffer_before, i);
	buffer[i] = 0;
	free(*buffer_before);
	return (buffer);
}

static void	keep_next_line(t_memstr *memstr, t_memstr *list)
{
	char	*line_next;
	int		len_skip;

	line_next = ft_memchr(lstlast(list)->buffer, '\n', BUFFER_SIZE);
	while (line_next)
	{
		len_skip = (size_t)line_next + 1 - (size_t)lstlast(list)->buffer;
		if (BUFFER_SIZE - len_skip <= 0)
			break ;
		ft_memcpy(memstr->buffer, line_next + 1, lstlast(list)->len - len_skip);
		memstr->len = lstlast(list)->len - len_skip;
		while (BUFFER_SIZE - len_skip > (int)lstlast(list)->len)
		{
			len_skip++;
			memstr->buffer[BUFFER_SIZE - len_skip] = 0;
		}
		return ;
	}
	len_skip = -1;
	while (len_skip < BUFFER_SIZE)
		memstr->buffer[++len_skip] = 0;
	memstr->len = 0;
}

static char	*stralloc(t_memstr *list)
{
	t_memstr	*ptr;
	char		*buffer;
	size_t		len;

	len = 0;
	ptr = list;
	while (ptr != NULL)
	{
		len += ptr->len;
		ptr = ptr->next;
	}
	buffer = (char *)malloc(sizeof(char) * (len + 1));
	if (buffer == NULL)
		return (NULL);
	len = 0;
	while (list != NULL)
	{
		ft_memcpy(buffer + len, list->buffer, list->len);
		len += list->len;
		list = list->next;
	}
	buffer[len] = 0;
	return (buffer);
}

static int	get_line(t_memstr **list, t_memstr memstr, int fd)
{
	int			ret;
	t_memstr	*tmp;

	ret = memstr.len;
	*list = lstnew();
	tmp = (t_memstr *)0x42;
	while (lstlast(*list) != NULL && tmp != NULL)
	{
		ft_memcpy(lstlast(*list)->buffer, memstr.buffer, ret);
		lstlast(*list)->len = ret; // 
		if (ft_memchr(memstr.buffer, '\n', ret))
			break ;
		ret = read(fd, memstr.buffer, BUFFER_SIZE);
		if (ret < 0)
			return (-1);
		if (ret == 0)
			break ;
		tmp = lstnew();
		lstlast(*list)->next = tmp;
	}
	if (lstlast(*list) == NULL)
		return (-1);
	return (1);
}

char	*get_next_line(int fd)
{
	static t_memstr	memstr;
	t_memstr		*list;
	char			*buffer;
	int				ret;

	ret = get_line(&list, memstr, fd);
	if (ret < 0)
	{
		memstr.len = 0;
		return (free_lst(&list));
	}
	buffer = stralloc(list);
	if (buffer != NULL)
	{
		keep_next_line(&memstr, list);
		buffer = keep_line(&buffer);
	}
	free_lst(&list);
	if (buffer != NULL && *buffer == 0)
	{
		free(buffer);
		buffer = NULL;
	}
	return (buffer);
}
