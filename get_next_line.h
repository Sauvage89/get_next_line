/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lensauva <lensauva@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 21:04:01 by lensauva          #+#    #+#             */
/*   Updated: 2026/12/12 17:01:27 by lensauva         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */
#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1000
# endif

# include <stddef.h>
# include <stdio.h>

typedef struct s_memstr
{
	char			buffer[BUFFER_SIZE];
	size_t			len;
	struct s_memstr	*next;
}	t_memstr;

char		*get_next_line(int fd);
void		ft_memcpy(char *dst, char *src, size_t n);
char		*ft_memchr(char *mem, char c, size_t n);
void		*free_lst(t_memstr **list);
t_memstr	*lstlast(t_memstr *list);
t_memstr	*lstnew(void);


void	print_mem(t_memstr mem);

#endif
