/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_text.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lucerque <lucerque@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 05:34:34 by lucerque          #+#    #+#             */
/*   Updated: 2026/11/17 17:17:11 by lucerque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_char(va_list *args, char spec)
{
	char	c;

	(void)spec;
	c = (char)va_arg(*args, int);
	return (ft_write_all(&c, 1));
}

int	ft_print_string(va_list *args, char spec)
{
	const char	*str;

	(void)spec;
	str = va_arg(*args, const char *);
	if (!str)
		str = PF_NULL_STR;
	return (ft_write_all(str, ft_strlen(str)));
}

int	ft_print_percent(va_list *args, char spec)
{
	(void)args;
	(void)spec;
	return (ft_write_all("%", 1));
}
