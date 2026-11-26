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
	if (write(STDOUT_FILENO, &base[num % base_len], 1) != 1)
		return (-1);
	return (digits);
}

int	ft_put_number(uintmax_t num, const char *base,
		const char *prefix, t_flag *flags)
{
	int	digits;
	int	zeros;
	int	spaces;
	int	prefix_len;

	digits = ft_number_digits(num, base, flags);
	prefix_len = (int)ft_strlen(prefix);
	zeros = ft_number_zeros(digits, prefix_len, flags);
	if (zeros > INT_MAX - prefix_len - digits)
		return (-1);
	spaces = flags->width - prefix_len - zeros - digits;
	if (spaces < 0)
		spaces = 0;
	if (!flags->minus && ft_apply_padding(' ', spaces) < 0)
		return (-1);
	if (write(STDOUT_FILENO, prefix, prefix_len) != prefix_len)
		return (-1);
	if (ft_apply_padding('0', zeros) < 0)
		return (-1);
	if (ft_put_digits(num, base, digits) < 0)
		return (-1);
	if (flags->minus && ft_apply_padding(' ', spaces) < 0)
		return (-1);
	return (spaces + prefix_len + zeros + digits);
}
