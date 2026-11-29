/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lucerque <lucerque@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 21:10:23 by lucerque          #+#    #+#             */
/*   Updated: 2026/11/26 12:06:16 by lucerque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	ft_write_all(const char *buffer, size_t length)
{
	size_t	offset;
	ssize_t	bytes_written;

	if (length > INT_MAX)
		return (-1);
	offset = 0;
	while (offset < length)
	{
		bytes_written = write(STDOUT_FILENO, buffer + offset, length - offset);
		if (bytes_written <= 0)
			return (-1);
		offset += (size_t)bytes_written;
	}
	return ((int)length);
}

int	ft_apply_padding(char padding_char, int padding_size)
{
	int	chars_written;

	chars_written = 0;
	while (chars_written < padding_size)
	{
		if (ft_write_all(&padding_char, 1) < 0)
			return (-1);
		chars_written++;
	}
	return (chars_written);
}

size_t	ft_strnlen(const char *str, size_t max_len)
{
	size_t	len;

	len = 0;
	while (len < max_len && str[len])
		len++;
	return (len);
}
