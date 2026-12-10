/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lensauva <lensauva@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 18:21:18 by lensauva          #+#    #+#             */
/*   Updated: 2026/12/10 15:33:52 by lensauva         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"
#include <stdlib.h>

void	ft_bzero(void *ptr, size_t len)
{
	size_t	i;

	i = 0;
	while (i < len)
	{
		((char *)ptr)[i] = 0;
		i++;
	}
}

void	ft_memcpy(void *dst, void *src, size_t len_src)
{
	size_t	i;

	i = 0;
	while (i < len_src)
	{
		((char *)dst)[i] = ((char *)src)[i];
		i++;
	}
}

char	*ft_strndup(char *src, size_t len_src, size_t len_dst)
{
	char	*dst;
	size_t	i;

	i = 0;
	dst = (char *)malloc(sizeof(char) * (len_dst + 1));
	if (dst == NULL)
		return (NULL);
	while (i < len_src)
	{
		dst[i] = src[i];
		i++;
	}
	ft_bzero(dst + len_src, len_dst - len_src);
	return (dst);
}

char	*ft_strndup_free(char *src, size_t len)
{
	char	*dst;

	dst = ft_strndup(src, len, len + 1);
	dst[len + 1] = 0;
	free(src);
	return (dst);
}

void	ft_reset_memfile(t_memfile *memfile)
{
	ft_bzero(memfile->buffer, BUFFER_SIZE);
	memfile->len = 0;
}
