/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lucerque <lucerque@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 03:44:46 by lucerque          #+#    #+#             */
/*   Updated: 2026/12/09 23:54:57 by lucerque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	buf_refill(int fd, t_buf *buf)
{
	ssize_t	bytes_read;

	if (buf->read_pos < buf->data_len)
		return (BUF_READY);
	bytes_read = read(fd, buf->data, BUFFER_SIZE);
	buf->read_pos = 0;
	buf->data_len = 0;
	if (bytes_read < 0)
		return (BUF_ERROR);
	if (bytes_read == 0)
		return (BUF_EOF);
	buf->data_len = (size_t)bytes_read;
	return (BUF_READY);
}

static bool	line_grow(t_line *line, size_t needed)
{
	char	*new_str;
	size_t	new_cap;
	size_t	i;

	new_cap = LINE_CAP_MIN;
	if (line->cap > new_cap)
		new_cap = line->cap;
	while (new_cap < needed && new_cap <= SIZE_MAX / LINE_CAP_GROWTH)
		new_cap *= LINE_CAP_GROWTH;
	if (new_cap < needed)
		new_cap = needed;
	new_str = malloc(new_cap);
	if (!new_str)
		return (false);
	i = 0;
	while (i < line->len)
	{
		new_str[i] = line->str[i];
		i++;
	}
	free(line->str);
	line->str = new_str;
	line->cap = new_cap;
	return (true);
}

static bool	line_append(t_line *line, const char *src, size_t size)
{
	size_t	needed;
	size_t	i;

	if (size > SIZE_MAX - line->len - NUL_SIZE)
		return (false);
	needed = line->len + size + NUL_SIZE;
	if (needed > line->cap && !line_grow(line, needed))
		return (false);
	i = 0;
	while (i < size)
	{
		line->str[line->len] = src[i];
		line->len++;
		i++;
	}
	line->str[line->len] = NUL_BYTE;
	return (true);
}

static int	line_take(t_line *line, t_buf *buf)
{
	size_t	start;
	size_t	end;
	bool	has_newline;

	start = buf->read_pos;
	end = start;
	while (end < buf->data_len && buf->data[end] != NEWLINE)
		end++;
	has_newline = (end < buf->data_len);
	if (has_newline)
		end++;
	if (!line_append(line, buf->data + start, end - start))
		return (LINE_ERROR);
	buf->read_pos = end;
	if (has_newline)
		return (LINE_COMPLETE);
	return (LINE_PARTIAL);
}

char	*line_read(int fd, t_buf *buf)
{
	t_line	line;
	int		buf_status;
	int		line_status;

	line.str = NULL;
	line.len = 0;
	line.cap = 0;
	buf_status = BUF_READY;
	line_status = LINE_PARTIAL;
	while (line_status == LINE_PARTIAL && buf_status == BUF_READY)
	{
		buf_status = buf_refill(fd, buf);
		if (buf_status == BUF_READY)
			line_status = line_take(&line, buf);
	}
	if (buf_status != BUF_ERROR && line_status != LINE_ERROR)
		return (line.str);
	buf->read_pos = 0;
	buf->data_len = 0;
	free(line.str);
	return (NULL);
}
