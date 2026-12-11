/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lensauva <lensauva@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 23:40:59 by lensauva          #+#    #+#             */
/*   Updated: 2026/12/12 00:21:21 by lensauva         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

char	*free_lst(t_memstr **list)
{
	t_memstr	*ptr;

	while (*list != NULL && (*list)->next != NULL)
	{
		ptr = *lst;
		while (ptr->next->next != NULL)
			ptr = ptr->next;
		free(lstlast(*lst));
		ptr->next = NULL;
	}
	if (*list != NULL)
		free(*list);
	return (NULL);
}

static void	keep_next_line(t_memstr *memstr, t_memstr *list)
{
	char	*line;
	char	*line_next;
	int		len_skip;
	int		len_keep;

	while (ft_memchr(lstlast(list)->buffer, '\n', BUFFER_SIZE))
	{ 
		line = memstr->buffer;
		line_next = ft_memchr(line, '\n', BUFFER_SIZE) + 1;
		len_skip = (unsigned long)line_next - (unsigned long)line;
		len_keep = BUFFER_SIZE - len_skip;
		if (len_keep <= 0)
			break ;
		ft_memcpy(line, lstlast(list)->buffer, BUFFER_SIZE);
		ft_memcpy(line, line_next, len_keep);
		ft_bzero(line + len_keep, BUFFER_SIZE - len_keep);
		memstr->len = len_keep;
		return ;
	}
	ft_bzero(memstr->buffer, BUFFER_SIZE);
	memstr->len = 0;
}

static int	get_line(t_memstr **list, t_memstr memstr)
{
	int	ret;

	ret = memstr.len;
	*lst = lstnew();
	while (lstlast(*lst) != NULL)
	{
		ft_memcpy(lstlast(*lst)->buffer, memstr.buffer, ret);
		lstlast(*lst)->len = ret;
		if (!ft_memchr(memstr.buffer, '\n'))
			break ;
		ret = read(fd, memstr.buffer, BUFFER_SIZE);
		if (ret < 0)
			return (-1);
		if (ret == 0)
			break ;
		lstlast(*lst)->next = lstnew();
	}
	if (lstlast(*lst) == NULL)
		return (-1);
	return (1);
}

char	*get_next_line(int fd)
{
	static t_memstr	memstr;
	t_memstr		*list;
	char			*buffer;
	int				ret;

	ret = get_line(&list, memstr);
	if (ret < 0)
		return (free_lst(list));
	buffer = stralloc(list);
	if (buffer != NULL)
		keep_next_line(&memstr, &list);
	free_lst(&list);
	return (buffer);
}
