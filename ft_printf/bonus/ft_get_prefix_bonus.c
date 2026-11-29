/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_prefix_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lucerque <lucerque@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 03:04:41 by lucerque          #+#    #+#             */
/*   Updated: 2026/11/28 02:46:00 by lucerque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static const char	*ft_sign_prefix(int negative, t_flag *flags)
{
	if (negative)
		return ("-");
	if (flags->plus)
		return ("+");
	if (flags->space)
		return (" ");
	return ("");
}

static const char	*ft_hex_prefix(char conversion, uintmax_t num,
		t_flag *flags)
{
	if (!flags->hash || num == 0)
		return ("");
	if (conversion == 'X')
		return ("0X");
	return ("0x");
}

static const char	*ft_pointer_prefix(t_flag *flags)
{
	if (flags->plus)
		return ("+0x");
	if (flags->space)
		return (" 0x");
	return ("0x");
}

const char	*ft_get_prefix(char conversion, uintmax_t num, int negative,
		t_flag *flags)
{
	if (conversion == 'd' || conversion == 'i')
		return (ft_sign_prefix(negative, flags));
	if (conversion == 'x' || conversion == 'X')
		return (ft_hex_prefix(conversion, num, flags));
	if (conversion == 'p')
		return (ft_pointer_prefix(flags));
	return ("");
}
