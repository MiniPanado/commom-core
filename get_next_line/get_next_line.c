/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lucerque <lucerque@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 03:14:14 by lucerque          #+#    #+#             */
/*   Updated: 2026/12/09 23:54:37 by lucerque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static t_buf	buffer;

	if (fd < FD_MIN || fd > FD_MAX)
		return (NULL);
	if (BUFFER_SIZE <= 0)
		return (NULL);
	return (line_read(fd, &buffer));
}
