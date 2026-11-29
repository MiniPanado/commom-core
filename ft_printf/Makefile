
NAME                    = libftprintf.a

CC                      = cc
CFLAGS                  = -Wall -Wextra -Werror

AR                      = ar rcs
CP                      = cp
RM                      = rm -f
RMDIR                   = rm -rf
MKDIR                   = mkdir -p

LIBFT_DIR               = libft
MANDATORY_DIR           = mandatory
BONUS_DIR               = bonus
OBJS_DIR                = objs

LIBFT                   = $(LIBFT_DIR)/libft.a

MANDATORY_HEADER        = $(MANDATORY_DIR)/ft_printf.h
BONUS_HEADER            = $(BONUS_DIR)/ft_printf_bonus.h
LIBFT_HEADER            = $(LIBFT_DIR)/libft.h

# ─────────────────────────────────────────────
# Source files
# ─────────────────────────────────────────────

MANDATORY_FILES :=
MANDATORY_FILES += ft_printf.c
MANDATORY_FILES += ft_printf_utils.c
MANDATORY_FILES += ft_print_text.c
MANDATORY_FILES += ft_print_num.c

BONUS_FILES :=
BONUS_FILES += ft_printf_bonus.c
BONUS_FILES += ft_printf_utils_bonus.c
BONUS_FILES += ft_print_text_bonus.c
BONUS_FILES += ft_print_num_bonus.c
BONUS_FILES += ft_get_prefix_bonus.c
BONUS_FILES += ft_print_num_utils_bonus.c
BONUS_FILES += ft_parse_flags_bonus.c
BONUS_FILES += ft_parse_flags_utils_bonus.c

# ─────────────────────────────────────────────
# Objects
# ─────────────────────────────────────────────

MANDATORY_OBJS = $(addprefix $(OBJS_DIR)/$(MANDATORY_DIR)/, \
	$(MANDATORY_FILES:.c=.o))

BONUS_OBJS = $(addprefix $(OBJS_DIR)/$(BONUS_DIR)/, \
	$(BONUS_FILES:.c=.o))

INCLUDES = -I$(LIBFT_DIR)

# ─────────────────────────────────────────────
# Main
# ─────────────────────────────────────────────

all: $(NAME)

$(NAME): $(LIBFT) $(MANDATORY_OBJS)
	$(CP) $(LIBFT) $(NAME)
	$(AR) $(NAME) $(MANDATORY_OBJS)
	@echo "Mandatory $(NAME) built successfully!"

bonus: $(LIBFT) $(BONUS_OBJS)
	$(CP) $(LIBFT) $(NAME)
	$(AR) $(NAME) $(BONUS_OBJS)
	@echo "Bonus $(NAME) built successfully!"

# ─────────────────────────────────────────────
# Libft
# ─────────────────────────────────────────────

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

# ─────────────────────────────────────────────
# Compilation
# ─────────────────────────────────────────────

$(OBJS_DIR)/$(MANDATORY_DIR)/%.o: $(MANDATORY_DIR)/%.c \
	$(MANDATORY_HEADER) $(LIBFT_HEADER)
	$(MKDIR) $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -I$(MANDATORY_DIR) -c $< -o $@

$(OBJS_DIR)/$(BONUS_DIR)/%.o: $(BONUS_DIR)/%.c \
	$(BONUS_HEADER) $(LIBFT_HEADER)
	$(MKDIR) $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -I$(BONUS_DIR) -c $< -o $@

# ─────────────────────────────────────────────
# Cleaning
# ─────────────────────────────────────────────

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	$(RMDIR) $(OBJS_DIR)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(RM) $(NAME)

re: fclean
	$(MAKE) all

rebonus: fclean
	$(MAKE) bonus

# ─────────────────────────────────────────────
# Information
# ─────────────────────────────────────────────

info:
	@echo "Library:           $(NAME)"
	@echo "Compiler:          $(CC)"
	@echo "Flags:             $(CFLAGS)"
	@echo "Mandatory files:   $(words $(MANDATORY_FILES))"
	@echo "Bonus files:       $(words $(BONUS_FILES))"
	@echo "Libft directory:   $(LIBFT_DIR)"
	@echo "Objects directory: $(OBJS_DIR)"

.PHONY: all bonus clean fclean re rebonus info
