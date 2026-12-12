/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lensauva <lensauva@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 14:20:50 by lensauva          #+#    #+#             */
/*   Updated: 2026/12/12 16:25:21 by lensauva         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "get_next_line.h"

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

void	*free_lst(t_memstr **list)
{
	t_memstr	*ptr;

	while (*list != NULL && (*list)->next != NULL)
	{
		ptr = *list;
		while (ptr->next->next != NULL)
			ptr = ptr->next;
		free(lstlast(*list));
		ptr->next = NULL;
	}
	if (*list != NULL)
		free(*list);
	return (NULL);
}

t_memstr	*lstlast(t_memstr *list)
{
	while (list != NULL && list->next != NULL)
		list = list->next;
	return (list);
}

t_memstr	*lstnew(void)
{
	t_memstr	*new;
	int			i;

	new = (t_memstr *)malloc(sizeof(t_memstr));
	if (new == NULL)
		return (NULL);
	new->next = 0;
	new->len = 0;
	i = -1;
	while (i < BUFFER_SIZE)
		new->buffer[++i] = 0;
	return (new);
}

void	print_mem(t_memstr mem)
{
	size_t	i;

	printf("memory :\n");
	i = 0;
	while (i < mem.len)
	{
		printf("%zu '%c'\n", i, mem.buffer[i]);
		i++;
	}
	printf("end\n");
}
