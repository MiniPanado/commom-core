/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lucerque <lucerque@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 03:14:21 by lucerque          #+#    #+#             */
/*   Updated: 2026/12/05 04:21:24 by lucerque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H

# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1024
# endif

# if BUFFER_SIZE <= 0
#  error "BUFFER_SIZE must be positive"
# endif

# define MAX_FD 1024

typedef struct s_buf
{
	size_t	pos;
	size_t	len;
	char	data[BUFFER_SIZE];
}	t_buf;

typedef struct s_line
{
	char	*str;
	size_t	len;
	size_t	cap;
}	t_line;

char	*get_next_line(int fd);

#endif
