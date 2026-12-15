/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lensauva <lensauva@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 06:15:54 by lensauva          #+#    #+#             */
/*   Updated: 2026/12/15 08:58:38 by lensauva         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"
#include <stdlib.h>

int	realloc_buffer(char **buffer, size_t *max)
{
	char	*new;
	size_t	len;

	*max *= GROWTH_FACTOR;
	new = malloc(sizeof(char) * (*max + 1));
	if (new != NULL)
	{
		len = ft_strlen(*buffer);
		ft_memcpy(new, *buffer, len);
		new[len] = 0;
	}
	free(*buffer);
	*buffer = new;
	if (new == NULL)
		return (ERROR_MALLOC);
	return (1);
}

size_t	ft_strlen(char *buffer)
{
	size_t	i;

	i = 0;
	while (buffer[i])
		i++;
	return (i);
}

char	*ft_strchr(char *buffer, char c)
{
	while (*buffer && *buffer != c)
		buffer++;
	if (*buffer == 0)
		return (NULL);
	return (buffer);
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
