NAME			= libftprintf.a
LIBFT			= libft/libft.a

CC				= cc
CFLAGS			= -Wall -Wextra -Werror
AR				= ar rcs
RM				= rm -f

MANDATORY_SRCS	= mandatory/ft_printf.c mandatory/ft_printf_utils.c \
				  mandatory/ft_print_text.c mandatory/ft_print_num.c

BONUS_SRCS		= bonus/ft_printf_bonus.c bonus/ft_printf_utils_bonus.c \
				  bonus/ft_print_text_bonus.c bonus/ft_print_num_bonus.c \
				  bonus/ft_get_prefix_bonus.c \
				  bonus/ft_print_num_utils_bonus.c \
				  bonus/ft_parse_flags_bonus.c \
				  bonus/ft_parse_flags_utils_bonus.c

MANDATORY_OBJS	= $(MANDATORY_SRCS:.c=.o)
BONUS_OBJS		= $(BONUS_SRCS:.c=.o)

# make bonus runs make again with WITH_BONUS set.
# The objects of the other part are deleted, so switching always rebuilds.
ifdef WITH_BONUS
OBJS			= $(BONUS_OBJS)
OTHER_OBJS		= $(MANDATORY_OBJS)
else
OBJS			= $(MANDATORY_OBJS)
OTHER_OBJS		= $(BONUS_OBJS)
endif

all: $(NAME)

bonus:
	$(MAKE) WITH_BONUS=1 all

$(NAME): $(LIBFT) $(OBJS)
	cp $(LIBFT) $@
	$(AR) $@ $(OBJS)
	$(RM) $(OTHER_OBJS)

# FORCE runs libft's Makefile every time, so libft changes are noticed.
$(LIBFT): FORCE
	$(MAKE) -C libft

%.o: %.c mandatory/ft_printf.h bonus/ft_printf_bonus.h libft/libft.h
	$(CC) $(CFLAGS) -Ilibft -I$(<D) -c $< -o $@

clean:
	$(MAKE) -C libft clean
	$(RM) $(MANDATORY_OBJS) $(BONUS_OBJS)

fclean: clean
	$(MAKE) -C libft fclean
	$(RM) $(NAME)

re: fclean all

FORCE:

.PHONY: all bonus clean fclean re FORCE
