/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_num_utils_bonus.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lucerque <lucerque@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 18:35:46 by lucerque          #+#    #+#             */
/*   Updated: 2026/11/24 21:04:38 by lucerque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	ft_number_digits(uintmax_t num, const char *base,
		t_flag *flags)
{
	size_t	base_len;
	int		digits;

	if (num == 0 && flags->precision == 0)
		return (0);
	base_len = ft_strlen(base);
	digits = 1;
	while (num >= base_len)
	{
		num /= base_len;
		digits++;
	}
	return (digits);
}

static int	ft_number_zeros(int digits, int prefix_len, t_flag *flags)
{
	int	zeros;

	zeros = 0;
	if (flags->precision > digits)
		zeros = flags->precision - digits;
	if (flags->zero && flags->width - prefix_len - digits > zeros)
		zeros = flags->width - prefix_len - digits;
	return (zeros);
}

static int	ft_put_digits(uintmax_t num, const char *base,
		int digits)
{
	size_t	base_len;

	if (digits == 0)
		return (0);
	base_len = ft_strlen(base);
	if (num >= base_len)
	{
		if (ft_put_digits(num / base_len, base, digits - 1) < 0)
			return (-1);
	}
	if (ft_write_all(&base[num % base_len], 1) < 0)
		return (-1);
	return (digits);
}

static int	ft_number_layout(t_layout *layout, t_flag *flags)
{
	layout->zeros = ft_number_zeros(layout->digits, layout->prefix_len, flags);
	if (layout->zeros > INT_MAX - layout->prefix_len - layout->digits)
		return (-1);
	layout->spaces = flags->width - layout->prefix_len - layout->zeros
		- layout->digits;
	if (layout->spaces < 0)
		layout->spaces = 0;
	return (0);
}

int	ft_put_number(uintmax_t num, const char *base,
		const char *prefix, t_flag *flags)
{
	t_layout	layout;

	layout.digits = ft_number_digits(num, base, flags);
	layout.prefix_len = (int)ft_strlen(prefix);
	if (ft_number_layout(&layout, flags) < 0)
		return (-1);
	if (!flags->minus && ft_apply_padding(' ', layout.spaces) < 0)
		return (-1);
	if (ft_write_all(prefix, (size_t)layout.prefix_len) < 0)
		return (-1);
	if (ft_apply_padding('0', layout.zeros) < 0)
		return (-1);
	if (ft_put_digits(num, base, layout.digits) < 0)
		return (-1);
	if (flags->minus && ft_apply_padding(' ', layout.spaces) < 0)
		return (-1);
	return (layout.spaces + layout.prefix_len + layout.zeros + layout.digits);
}
