/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lucerque <lucerque@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 20:11:15 by lucerque          #+#    #+#             */
/*   Updated: 2026/11/26 13:35:52 by lucerque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_BONUS_H

# define FT_PRINTF_BONUS_H

# include "libft.h"
# include <stdarg.h>

# define PF_NULL_STR	"(null)"
# define PF_NULL_PTR	"(nil)"

# define BASE_DEC		"0123456789"
# define BASE_HEX_LOWER	"0123456789abcdef"
# define BASE_HEX_UPPER	"0123456789ABCDEF"

typedef struct s_flag
{
	int	minus;
	int	plus;
	int	zero;
	int	hash;
	int	space;
	int	width;
	int	precision;
}	t_flag;

typedef int	(*t_handler)(va_list *args, t_flag *flags, char spec);

typedef struct s_conv
{
	char		spec;
	t_handler	handler;
}	t_conv;

typedef struct s_layout
{
	int	digits;
	int	zeros;
	int	spaces;
	int	prefix_len;
}	t_layout;

/* ---- API required by the subject ---- */
int			ft_printf(const char *format, ...);

/* ---- Conversions: c s p d i u x X % ---- */
int			ft_print_char_bonus(va_list *args, t_flag *flags, char spec);
int			ft_print_string_bonus(va_list *args, t_flag *flags, char spec);
int			ft_print_percent_bonus(va_list *args, t_flag *flags, char spec);

int			ft_print_int_bonus(va_list *args, t_flag *flags, char spec);
int			ft_print_uint_bonus(va_list *args, t_flag *flags, char spec);
int			ft_print_hex_bonus(va_list *args, t_flag *flags, char spec);
int			ft_print_pointer_bonus(va_list *args, t_flag *flags, char spec);

/* --- Utils --- */
int			ft_write_all(const char *buffer, size_t length);
int			ft_apply_padding(char padding_char, int padding_size);
size_t		ft_strnlen(const char *str, size_t max_len);
int			ft_print_padded(const char *content, size_t content_length,
				t_flag *flags);
const char	*ft_get_prefix(char conversion, uintmax_t num, int negative,
				t_flag *flags);
int			ft_parse_flags(const char **format, t_flag *flags, va_list *args);

void		ft_init_flags(t_flag *flags);
void		ft_parse_flag_chars(const char **format, t_flag *flags);
int			ft_parse_number(const char **format, int *number);
void		ft_normalize_flags(t_flag *flags);
int			ft_put_number(uintmax_t num, const char *base,
				const char *prefix, t_flag *flags);

#endif
