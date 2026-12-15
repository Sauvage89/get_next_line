/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lensauva <lensauva@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 21:04:01 by lensauva          #+#    #+#             */
/*   Updated: 2026/12/15 01:01:47 by lensauva         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */
#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 100
# endif
# define NB_MAX_FD 1024
# define ERROR_READ -1
# define ERROR_MALLOC -2

# include <stddef.h>

# if BUFFER_SIZE < 1
#  error "Erreur: BUFFER_SIZE must be at least greater than 0"
#  undef BUFFER_SIZE
#  define BUFFER_SIZE 0
# endif

typedef struct s_strstatic
{
	char			str[BUFFER_SIZE];
	size_t			len;
}	t_strstatic;

typedef struct s_stralloc
{
	char	*str;
	size_t	len;
}	t_stralloc;

char		*get_next_line(int fd);
void		ft_memcpy(char *dst, char *src, size_t n);
char		*ft_memchr(char *mem, char c, size_t n);
void		stralloc_realloc(t_stralloc **stralloc, size_t *max);
void		*free_stralloc(t_stralloc **stralloc);
#endif
