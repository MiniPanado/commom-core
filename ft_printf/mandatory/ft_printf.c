/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lucerque <lucerque@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 18:48:34 by lucerque          #+#    #+#             */
/*   Updated: 2026/11/20 08:47:02 by lucerque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_dispatch(va_list *args, char spec)
{
	const t_conv	convs[] = {
	{'c', ft_print_char},
	{'s', ft_print_string},
	{'p', ft_print_pointer},
	{'d', ft_print_int},
	{'i', ft_print_int},
	{'u', ft_print_uint},
	{'x', ft_print_hex},
	{'X', ft_print_hex},
	{'%', ft_print_percent},
	{0, NULL}};
	size_t			i;

	i = 0;
	while (convs[i].spec)
	{
		if (convs[i].spec == spec)
			return (convs[i].handler(args, spec));
		i++;
	}
	return (-1);
}

static int	ft_print_conversion(va_list *args, const char **format)
{
	(*format)++;
	return (ft_dispatch(args, **format));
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
		if (ret < 0)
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
