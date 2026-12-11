/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lensauva <lensauva@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 21:04:01 by lensauva          #+#    #+#             */
/*   Updated: 2026/12/11 21:04:45 by lensauva         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */
#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 15
# endif
# define ERROR_MALLOC -2

# include <stddef.h>

typedef struct s_memstr
{
	char			buffer[BUFFER_SIZE];
	size_t			len;
	struct s_memstr	*next;
}	t_memstr;

void	ft_bzero(void *ptr, size_t len);
void	ft_memcpy(void *dst, void *src, size_t len_src);
char	*get_next_line(int fd);
void	ft_reset_memfile(t_memfile *memfile);
char	*ft_strndup_free(char *src, size_t len);
char	*ft_strndup(char *src, size_t len_src, size_t len_dst);

#endif
