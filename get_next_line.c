/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lensauva <lensauva@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:28:36 by lensauva          #+#    #+#             */
/*   Updated: 2026/11/30 22:45:30 by lensauva         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

static void	*ft_memdup(void *src, size_t len_src, size_t len_dst)
{
}

static void	ft_memadd(void *ptr, size_t len, size_t len_add)
{
}

static void	*ft_memchr(void *ptr, size_t len_ptr, char c)
{

}


void	ft_bzero(void *ptr, size_t len)
{
}

static ssize_t	get_line(char *buffer, size_t len_buffer, char *buffer_line, int fd)
{
	ssize_t	ret;
	ssize_t	ret_tmp;
	size_t	i;

	i = 0;
	ret = len_buffer;
	buffer_line = ft_memdup(buffer, len_buffer, BUFFER_SIZE + 1);
	while (buffer_line != 0 && !ft_memchr(buffer_line, ret, '\n'))
	{
		ret_tmp = read(fd, buffer_line + len_buffer + (BUFFER_SIZE * i), BUFFER_SIZE - len_buffer);
		if (ret_tmp < 0)
			return (-2);
		ret += ret_tmp;
		if (ft_memchr(buffer_line, ret, '\n') || ret_tmp < BUFFER_SIZE - len_buffer)
			break ;
		i++;
		len_buffer = 0;
		ft_memadd(buffer_line, BUFFER_SIZE * i, BUFFER_SIZE);
	}
	if (buffer_line == 0)
		return (-1);
	return (ret);
}

void	ft_memcpy(void *dst, void *src, size_t len_src)
{
}

char	*get_next_line(int fd)
{
	static t_memstr	keep_line;
	char			*buffer_line;
	ssize_t			len_buffer_line;

	len_buffer_line = get_line(keep_line.buffer, keep_line.len, buffer_line, fd);
	if (len_buffer_line != -1)
		free(buffer_line);
	if (len_buffer_line <= 0)
		return (NULL);
	if (!ft_memchr(buffer_line, len_buffer_line, '\n'))
	{
		ft_bzero(keep_line, BUFFER_SIZE);
		buffer_line[len_buffer_line] = 0;
		return (buffer_line);
	}
	keep_line.len = len_buffer_line - ft_memchr(buffer_line, len_buffer_line, '\n') - buffer_line;
	ft_memcpy(keep_line.buffer, ft_memchr(buffer_line, len_buffer_line, '\n'), keep_line.len);
	buffer_line[ft_memchr(buffer_line, len_buffer_line, '\n') - buffer_line] = 0;
	return (buffer_line);
}
