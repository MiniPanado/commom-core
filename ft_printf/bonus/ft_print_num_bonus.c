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

int	ft_print_int_bonus(va_list *args, t_flag *flags, char spec)
{
	int			num;
	uintmax_t	magnitude;
	const char	*prefix;

	num = va_arg(*args, int);
	prefix = ft_get_prefix(spec, 0, num < 0, flags);
	magnitude = (uintmax_t)num;
	if (num < 0)
		magnitude = -magnitude;
	return (ft_put_number(magnitude, BASE_DEC, prefix, flags));
}

int	ft_print_uint_bonus(va_list *args, t_flag *flags, char spec)
{
	unsigned int	num;
	const char		*prefix;

	num = va_arg(*args, unsigned int);
	prefix = ft_get_prefix(spec, num, 0, flags);
	return (ft_put_number(num, BASE_DEC, prefix, flags));
}

int	ft_print_hex_bonus(va_list *args, t_flag *flags, char spec)
{
	unsigned int	num;
	const char		*prefix;
	const char		*base;

	num = va_arg(*args, unsigned int);
	prefix = ft_get_prefix(spec, num, 0, flags);
	base = BASE_HEX_LOWER;
	if (spec == 'X')
		base = BASE_HEX_UPPER;
	return (ft_put_number(num, base, prefix, flags));
}

int	ft_print_pointer_bonus(va_list *args, t_flag *flags, char spec)
{
	void		*ptr;
	uintmax_t	address;
	const char	*prefix;

	ptr = va_arg(*args, void *);
	if (!ptr)
		return (ft_print_padded(PF_NULL_PTR, ft_strlen(PF_NULL_PTR), flags));
	address = (uintmax_t)(uintptr_t)ptr;
	prefix = ft_get_prefix(spec, address, 0, flags);
	return (ft_put_number(address, BASE_HEX_LOWER, prefix, flags));
}
