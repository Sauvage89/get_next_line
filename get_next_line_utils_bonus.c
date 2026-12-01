/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lensauva <lensauva@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 18:21:18 by lensauva          #+#    #+#             */
/*   Updated: 2026/12/01 19:31:19 by lensauva         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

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

void	ft_reset_memfile(t_memfile *memfile)
{
	ft_bzero(memfile->buffer, BUFFER_SIZE);
	memfile->len = 0;
}
