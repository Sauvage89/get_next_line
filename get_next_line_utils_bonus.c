/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lensauva <lensauva@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 18:21:18 by lensauva          #+#    #+#             */
/*   Updated: 2026/12/01 18:23:35 by lensauva         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>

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
