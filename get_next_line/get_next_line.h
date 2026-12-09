/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lucerque <lucerque@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 03:14:21 by lucerque          #+#    #+#             */
/*   Updated: 2026/12/09 23:54:22 by lucerque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H

# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>
# include <stdbool.h>
# include <stdint.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1024
# endif

# define FD_MIN 0
# define FD_MAX 1024

# define NEWLINE '\n'
# define NUL_BYTE '\0'
# define NUL_SIZE 1

# define LINE_CAP_MIN 64
# define LINE_CAP_GROWTH 2

# define BUF_READY 1
# define BUF_EOF 0
# define BUF_ERROR -1

# define LINE_COMPLETE 1
# define LINE_PARTIAL 0
# define LINE_ERROR -1

typedef struct s_buf
{
	size_t	read_pos;
	size_t	data_len;
	char	data[BUFFER_SIZE];
}	t_buf;

typedef struct s_line
{
	char	*str;
	size_t	len;
	size_t	cap;
}	t_line;

char	*get_next_line(int fd);

char	*line_read(int fd, t_buf *buf);

#endif
