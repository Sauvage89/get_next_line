/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lensauva <lensauva@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:23:32 by lensauva          #+#    #+#             */
/*   Updated: 2026/12/07 18:34:59 by lensauva         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */
#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 5
# endif
# define ERROR_MALLOC -2
# define NB_FD_MAX 1024

# include <stddef.h>

typedef struct s_memfile
{
	char	buffer[BUFFER_SIZE];
	size_t	len;
}	t_memfile;

void	ft_bzero(void *ptr, size_t len);
void	ft_memcpy(void *dst, void *src, size_t len_src);
char	*get_next_line(int fd);
void	ft_reset_memfile(t_memfile *memfile);
char	*ft_strndup_free(char *src, size_t len);
char	*ft_strndup(char *src, size_t len_src, size_t len_dst);

#endif
