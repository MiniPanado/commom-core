/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_num_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lucerque <lucerque@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 22:23:15 by lucerque          #+#    #+#             */
/*   Updated: 2026/11/25 00:42:13 by lucerque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

const char	*ft_get_prefix(char conversion, uintmax_t num, int negative,
		t_flag *flags)
{
	if (conversion == 'd' || conversion == 'i')
	{
		if (negative)
			return ("-");
		if (flags->plus)
			return ("+");
		if (flags->space)
			return (" ");
	}
	if (conversion == 'x' && flags->hash && num != 0)
		return ("0x");
	if (conversion == 'X' && flags->hash && num != 0)
		return ("0X");
	if (conversion == 'p' && flags->plus)
		return ("+0x");
	if (conversion == 'p' && flags->space)
		return (" 0x");
	if (conversion == 'p')
		return ("0x");
	return ("");
}

int	ft_print_int_bonus(va_list *args, t_flag *flags)
{
	int			num;
	uintmax_t	magnitude;
	const char	*prefix;

	num = va_arg(*args, int);
	prefix = ft_get_prefix('d', 0, num < 0, flags);
	magnitude = (uintmax_t)num;
	if (num < 0)
		magnitude = -magnitude;
	return (ft_put_number(magnitude, BASE_DEC, prefix, flags));
}

int	ft_print_uint_bonus(va_list *args, t_flag *flags)
{
	unsigned int	num;
	const char		*prefix;

	num = va_arg(*args, unsigned int);
	prefix = ft_get_prefix('u', num, 0, flags);
	return (ft_put_number(num, BASE_DEC, prefix, flags));
}

int	ft_print_hex_bonus(va_list *args, t_flag *flags, int is_upper)
{
	unsigned int	num;
	const char		*prefix;
	const char		*base;

	num = va_arg(*args, unsigned int);
	if (is_upper)
	{
		prefix = ft_get_prefix('X', num, 0, flags);
		base = BASE_HEX_UPPER;
	}
	else
	{
		prefix = ft_get_prefix('x', num, 0, flags);
		base = BASE_HEX_LOWER;
	}
	return (ft_put_number(num, base, prefix, flags));
}

int	ft_print_pointer_bonus(va_list *args, t_flag *flags)
{
	void		*ptr;
	uintmax_t	address;
	const char	*prefix;

	ptr = va_arg(*args, void *);
	if (!ptr)
		return (ft_print_padded(PF_NULL_PTR, ft_strlen(PF_NULL_PTR), flags));
	address = (uintmax_t)(uintptr_t)ptr;
	prefix = ft_get_prefix('p', address, 0, flags);
	return (ft_put_number(address, BASE_HEX_LOWER, prefix, flags));
}
