/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lucerque <lucerque@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 18:48:34 by lucerque          #+#    #+#             */
/*   Updated: 2026/11/26 13:36:05 by lucerque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	ft_dispatch(va_list *args, t_flag *flags, char spec)
{
	const t_conv	convs[] = {
	{'c', ft_print_char_bonus},
	{'s', ft_print_string_bonus},
	{'p', ft_print_pointer_bonus},
	{'d', ft_print_int_bonus},
	{'i', ft_print_int_bonus},
	{'u', ft_print_uint_bonus},
	{'x', ft_print_hex_bonus},
	{'X', ft_print_hex_bonus},
	{'%', ft_print_percent_bonus},
	{0, NULL}};
	size_t			i;

	i = 0;
	while (convs[i].spec)
	{
		if (convs[i].spec == spec)
			return (convs[i].handler(args, flags, spec));
		i++;
	}
	return (-1);
}

static int	ft_print_conversion(va_list *args, const char **format)
{
	t_flag	flags;

	(*format)++;
	if (ft_parse_flags(format, &flags, args) < 0)
		return (-1);
	return (ft_dispatch(args, &flags, **format));
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		total;
	int		ret;

	if (!format)
		return (-1);
	va_start(args, format);
	total = 0;
	while (*format)
	{
		if (*format == '%')
			ret = ft_print_conversion(&args, &format);
		else
			ret = ft_write_all(format, 1);
		if (ret < 0 || total > INT_MAX - ret)
		{
			va_end(args);
			return (-1);
		}
		total += ret;
		format++;
	}
	va_end(args);
	return (total);
}
