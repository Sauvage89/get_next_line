/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lensauva <lensauva@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 06:25:19 by lensauva          #+#    #+#             */
/*   Updated: 2026/12/15 08:57:11 by lensauva         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */
#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <stddef.h>
# include <stdio.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1
# endif

# ifndef FD_MAX
#  define FD_MAX 1024
# else
#  undef FD_MAX
#  define FD_MAX 1024
# endif

# ifndef BASE_ALLOC
#  define BASE_ALLOC 1024
# else
#  undef BASE_ALLOC 
#  define BASE_ALLOC 1024
# endif

# ifndef GROWTH_FACTOR
#  define GROWTH_FACTOR 2
# else
#  undef GROWTH_FACTOR 
#  define GROWTH_FACTOR 2
# endif

# ifndef ERROR_READ
#  define ERROR_READ -1
# else
#  undef ERROR_READ
#  define ERROR_READ -1
# endif

# ifndef ERROR_READ
#  define ERROR_MALLOC -2
# else
#  undef ERROR_MALLOC
#  define ERROR_MALLOC -2
# endif

char	*get_next_line(int fd);
void	ft_memcpy(char *dst, char *src, size_t n);
char	*ft_strchr(char *buffer, char c);
size_t	ft_strlen(char *buffer);
int		realloc_buffer(char **buffer, size_t *max);

#endif
