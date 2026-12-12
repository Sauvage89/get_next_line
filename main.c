/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lensauva <lensauva@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 15:43:30 by lensauva          #+#    #+#             */
/*   Updated: 2026/12/12 21:18:02 by lensauva         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*buffer;

	fd = 0;
	buffer = (char *)0x42;
	while (buffer)
	{
		buffer = get_next_line(fd);
		printf("%s", buffer);
		free(buffer);
	}
	printf("\nsuccess\n");
}
