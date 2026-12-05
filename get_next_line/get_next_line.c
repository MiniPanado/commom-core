/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lucerque <lucerque@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 03:14:14 by lucerque          #+#    #+#             */
/*   Updated: 2026/12/05 04:22:23 by lucerque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static t_buf	buffer;

	if (fd < 0 || fd > MAX_FD)
	{
		return (NULL);
	}
	return (read_line(fd, buffer));
}


#include <stdio.h>

int	main(void)
{
	printf("%s\n", get_next_line(0));
}
