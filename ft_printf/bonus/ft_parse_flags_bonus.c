/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parse_flags_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lucerque <lucerque@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 14:01:55 by lucerque          #+#    #+#             */
/*   Updated: 2026/11/28 02:46:14 by lucerque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	ft_parse_width(const char **format, t_flag *flags, va_list *args)
{
	int	value;

	if (**format != '*')
		return (ft_parse_number(format, &flags->width));
	(*format)++;
	value = va_arg(*args, int);
	if (value == INT_MIN)
		return (-1);
	if (value < 0)
	{
		flags->minus = 1;
		value = -value;
	}
	flags->width = value;
	return (0);
}

static int	ft_parse_precision(const char **format, t_flag *flags,
		va_list *args)
{
	if (**format != '.')
		return (0);
	(*format)++;
	flags->precision = 0;
	if (**format != '*')
		return (ft_parse_number(format, &flags->precision));
	(*format)++;
	flags->precision = va_arg(*args, int);
	if (flags->precision < 0)
		flags->precision = -1;
	return (0);
}

int	ft_parse_flags(const char **format, t_flag *flags, va_list *args)
{
	ft_init_flags(flags);
	ft_parse_flag_chars(format, flags);
	if (ft_parse_width(format, flags, args) < 0)
		return (-1);
	if (ft_parse_precision(format, flags, args) < 0)
		return (-1);
	ft_normalize_flags(flags);
	return (0);
}
