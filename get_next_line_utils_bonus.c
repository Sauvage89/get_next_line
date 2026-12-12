/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lensauva <lensauva@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 14:20:50 by lensauva          #+#    #+#             */
/*   Updated: 2026/12/12 23:40:57 by lensauva         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "get_next_line_bonus.h"

char	*ft_memchr(char *mem, char c, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		if (mem[i] == c)
			return (mem + i);
		i++;
	}
	return (NULL);
}

void	ft_memcpy(char *dst, char *src, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		dst[i] = src[i];
		i++;
	}
}

void	stralloc_realloc(t_stralloc **stralloc, size_t *max)
{
	char	*buffer;

	if (*stralloc == NULL)
	{
		*stralloc = (t_stralloc *)malloc(sizeof(t_stralloc));
		if (*stralloc == NULL)
			return ;
		(*stralloc)->str = malloc(sizeof(char) * *max);
		(*stralloc)->len = 0;
		return ;
	}
	buffer = malloc(*max * 2);
	if (buffer != NULL)
		ft_memcpy(buffer, (*stralloc)->str, (*stralloc)->len);
	free((*stralloc)->str);
	(*stralloc)->str = buffer;
	*max *= 2;
}

void	*free_stralloc(t_stralloc **stralloc)
{
	if (*stralloc != NULL)
		free((*stralloc)->str);
	free(*stralloc);
	return (NULL);
}
