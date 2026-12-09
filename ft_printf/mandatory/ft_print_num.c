/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_num.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lucerque <lucerque@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 18:35:36 by lucerque          #+#    #+#             */
/*   Updated: 2026/11/29 18:35:40 by lucerque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_int(va_list *args, char spec)
{
	(void)spec;
	return ((int)ft_put_int(va_arg(*args, int)));
}

int	ft_print_uint(va_list *args, char spec)
{
	(void)spec;
	return ((int)ft_put_ulong_base(va_arg(*args, unsigned int), BASE_DEC));
}

int	ft_print_hex(va_list *args, char spec)
{
	const char	*base = BASE_HEX_LOWER;

	if (spec == 'X')
		base = BASE_HEX_UPPER;
	return ((int)ft_put_ulong_base(va_arg(*args, unsigned int), base));
}

int	ft_print_pointer(va_list *args, char spec)
{
	const void	*ptr = va_arg(*args, void *);
	ssize_t		ret;

	(void)spec;
	if (!ptr)
		return (ft_write_all(PF_NULL_PTR, PF_NULL_PTR_LEN));
	ret = ft_write_all(PF_PTR_PREFIX, PF_PTR_PREFIX_LEN);
	if (ret < 0)
		return (-1);
	ret = (int)ft_put_ulong_base((uintmax_t)(uintptr_t)ptr, BASE_HEX_LOWER);
	if (ret < 0)
		return (-1);
	return (ret + PF_PTR_PREFIX_LEN);
}
