*This project has been created as part of the 42 curriculum by lucerque.*

# ft_printf

## Description

`ft_printf()` is my own implementation of the C library `printf()`. The goal of the project is to learn how **variadic functions** work: the function receives a variable number of arguments and only learns how many there are, and of which types, at runtime, by reading the conversion specifiers in the format string.

The repository contains both parts of the 42 project:

- **Mandatory part** - the conversions `c s p d i u x X %`.
- **Bonus part** - the flags `-`, `0`, `.`, `#`, `+` and space, the minimum field width (also through `*`) and the precision (also through `.*`), for all conversions.

Output goes straight to `write()`. As the subject requires, the buffer management of the original `printf()` is not implemented. The output and the return value are compared against the glibc `printf()`.

## Instructions

### Requirements

- `cc` (GCC or Clang), `make` and `ar`.
- The `libft` sources and its `Makefile` are in the `libft/` folder. The main `Makefile` builds it and merges it into `libftprintf.a`.

### Compilation

From the root of the repository:

```sh
make          # mandatory part -> libftprintf.a
make bonus    # bonus part     -> libftprintf.a
```

Both commands compile with `cc -Wall -Wextra -Werror` and create `libftprintf.a` at the root. Running `make` twice does not relink. `make bonus` always archives the library again, and it does not detect which part was built last, so run `make fclean` (or use `make re` / `make rebonus`) when switching between the mandatory and the bonus part.

| Command | Description |
| --- | --- |
| `make` / `make all` | Builds the mandatory library. |
| `make bonus` | Builds the library with the bonus sources. |
| `make clean` | Removes the object files (`objs/` and libft's). |
| `make fclean` | `clean` plus `libftprintf.a` and `libft.a`. |
| `make re` | `fclean`, then `all`. |
| `make rebonus` | `fclean`, then `bonus`. |
| `make info` | Prints the build configuration. |

### Usage

`ft_printf.h` includes `libft.h`, so both folders must be on the include path. Mandatory part, with a `main.c` at the root:

```c
#include "ft_printf.h"

int	main(void)
{
	int	len;

	len = ft_printf("Char: %c | String: %s | Number: %d\n", 'A', "hello", -42);
	ft_printf("Hex: %x / %X | Unsigned: %u | Percent: %%\n", 255, 255, 4294967295u);
	ft_printf("Pointer: %p | NULL string: %s\n", NULL, NULL);
	ft_printf("The first line has %d characters.\n", len);
	return (0);
}
```

```sh
make
cc -Wall -Wextra -Werror -Imandatory -Ilibft main.c libftprintf.a -o example
./example
```

```
Char: A | String: hello | Number: -42
Hex: ff / FF | Unsigned: 4294967295 | Percent: %
Pointer: (nil) | NULL string: (null)
The first line has 38 characters.
```

Bonus part (the header is `ft_printf_bonus.h`):

```c
#include "ft_printf_bonus.h"

int	main(void)
{
	ft_printf("[%5d] [%-5d] [%05d] [%+d] [% d]\n", 42, 42, 42, 42, 42);
	ft_printf("[%#x] [%#X] [%.5d] [%8.3d] [%.0d]\n", 255, 255, 42, 42, 0);
	ft_printf("[%10s] [%-10s] [%.3s] [%*d]\n", "42 Lisboa", "42 Lisboa", "42 Lisboa", 6, 7);
	return (0);
}
```

```sh
make bonus
cc -Wall -Wextra -Werror -Ibonus -Ilibft main.c libftprintf.a -o example
./example
```

```
[   42] [42   ] [00042] [+42] [ 42]
[0xff] [0XFF] [00042] [     042] []
[ 42 Lisboa] [42 Lisboa ] [42 ] [     7]
```

## Features

### Function

```c
int	ft_printf(const char *format, ...);
```

Returns the number of characters written, or `-1` when:

- `format` is `NULL`;
- a call to `write()` fails;
- the format contains an unsupported conversion, or a `%` with nothing after it (undefined behavior in ISO C, handled here as an error);
- (bonus) a width or precision does not fit in an `int`, a `*` width receives `INT_MIN`, or the total length would exceed `INT_MAX`.

Output is not buffered, so characters written before the error stay written even though `-1` is returned.

### Conversions

| Specifier | Output |
| --- | --- |
| `%c` | One character. |
| `%s` | A string. `NULL` prints `(null)`. |
| `%p` | A pointer as `0x` followed by lowercase hexadecimal. `NULL` prints `(nil)`. |
| `%d` / `%i` | Signed decimal integer. |
| `%u` | Unsigned decimal integer. |
| `%x` / `%X` | Unsigned hexadecimal, lowercase / uppercase. |
| `%%` | A percent sign. |

The `(null)` and `(nil)` outputs follow the glibc behavior, which is the reference used on the 42 campus. Other C libraries may differ.

### Bonus: flags, width and precision

The format of a conversion is `%[flags][width][.precision]conversion`.

| Element | Behavior |
| --- | --- |
| `-` | Left-justify inside the field width. |
| `0` | Pad numbers with zeros instead of spaces. Ignored with `-`, and ignored for integers when a precision is given. |
| `+` | Always print the sign of `d`, `i` and `p`. |
| space | Print a space before non-negative `d`, `i` and `p`. Ignored with `+`. |
| `#` | Prefix non-zero `x` / `X` values with `0x` / `0X`. |
| width | Minimum field width, or `*` to read it from an `int` argument. A negative `*` value acts as `-` plus its absolute value. |
| `.precision` | For integers, the minimum number of digits (`.0` with the value `0` prints no digits). For `%s`, the maximum number of characters. A lone `.` means `0`. A negative `.*` value is ignored. |

Details that follow glibc: `%s` with `NULL` and a precision below 6 prints nothing, `%p` accepts `+` and space (`+0x...`, ` 0x...`), and `%%` ignores every flag.

## Algorithm and Data Structures

### Single pass over the format string

`ft_printf()` reads `format` once, from left to right, and never copies or modifies it. Each iteration does one of two things:

1. A regular character is written as it is.
2. A `%` calls the static `ft_print_conversion()` function, which hands the specifier to `ft_dispatch()`. That function looks it up in a table and calls the matching handler. Every handler reads its argument with `va_arg()` and returns the number of characters written, or `-1`.

`ft_printf()` adds each return value to a running total and stops at the first `-1`, after calling `va_end()`.

### Dispatch table

Each conversion is one row of a table of `t_conv`, a struct that pairs a specifier with a function pointer:

```c
typedef int	(*t_handler)(va_list *args, char spec);

typedef struct s_conv
{
	char		spec;
	t_handler	handler;
}	t_conv;
```

All handlers share the same signature, so the dispatcher is a loop that compares the specifier with each row and calls `handler(args, spec)`. The specifier is passed to the handler so that one function can serve several rows: `d` and `i` share `ft_print_int()`, and `x` and `X` share `ft_print_hex()`, which picks the alphabet from `spec`. In the bonus part the handler type also receives the `t_flag *`.

The table is a local array inside `ft_dispatch()`, not a global variable, as the project requires. Adding a conversion means writing its handler, declaring it in the header and adding one row. The Norm limits a function to 25 lines, so a single table function holds about 13 rows; beyond that, the table has to be split.

The `va_list` is passed **by pointer** so that every handler advances the same cursor. If it were passed by value, the next `va_arg()` would restart from a stale position, and the layout of `va_list` is platform-dependent.

### Recursive base conversion (mandatory)

`ft_put_ulong_base(uintmax_t nbr, const char *base)` prints a number in any base given as an alphabet string. The most significant digit must come out first, so the function recurses on `nbr / base_len` and writes `base[nbr % base_len]` while the calls return.

- **One routine for everything.** `%u` uses `"0123456789"`, `%x` uses `"0123456789abcdef"`, `%X` uses `"0123456789ABCDEF"`, and `%p` casts the pointer to `uintptr_t` and reuses the lowercase hexadecimal alphabet. The alphabets are macros in the header and work as lookup tables: `nbr % base_len` is the index of the digit.
- **`INT_MIN`.** `ft_put_int()` writes the `-` sign separately and converts the magnitude through `-(long long)nbr`, so `INT_MIN` does not overflow.
- **Bounded depth.** The recursion has one level per digit: at most 10 for `%d`, `%i` and `%u`, 8 for `%x` and `%X`, and 16 for `%p`.
- **No buffer.** There is no temporary array and no allocation, which also fits the subject's ban on reproducing the buffering of the original `printf()`.

### Output primitive

Every write goes through `ft_write_all(buffer, length)`, the only function that calls `write()`. It loops until the whole buffer is written, treats a partial write as progress and any failure as an error, and returns the length written or `-1`. Handlers add up the returned lengths, and `ft_printf()` stops at the first `-1`.

### Two-phase number layout (bonus)

With width, precision and flags, the amount of padding depends on the number of digits, so the digits cannot be written blindly. `ft_put_number()` first computes the layout and then writes it:

1. `ft_number_digits()` counts the digits (zero digits when the value is `0` and the precision is `0`).
2. `ft_number_layout()` fills a `t_layout` (digits, zeros, spaces, prefix length): the zeros come from the precision and from the `0` flag with the width, and the spaces are what remains of the width. It also rejects layouts that would not fit in an `int`.
3. The remaining width becomes spaces.
4. The output is written in this order: left spaces (unless `-`), prefix, zeros, digits, right spaces (with `-`).

The prefix (`-`, `+`, space, `0x`, `0X`, `+0x`, ` 0x`) is chosen by `ft_get_prefix()` from the conversion and the flags. It delegates to one small function per kind of prefix: sign (`d`, `i`), alternate form (`x`, `X`) and pointer (`p`). Knowing the layout beforehand means no buffer and no `malloc()`.

### Flag parsing (bonus)

All the formatting options live in one plain struct, kept on the stack and passed by pointer:

```c
typedef struct s_flag
{
	int	minus;
	int	plus;
	int	zero;
	int	hash;
	int	space;
	int	width;
	int	precision;	/* -1 means "not given" */
}	t_flag;
```

`ft_print_conversion()` calls `ft_parse_flags()` first and then `ft_dispatch()`. `ft_parse_flags()` fills the struct in three steps: initialize (`precision = -1`), read the flag characters, read the width, read the precision. A last step, `ft_normalize_flags()`, resolves conflicts: `-` cancels `0`, `+` cancels space, and a precision cancels `0`. Numbers are read with overflow checks, so a width such as `%99999999999d` returns `-1` instead of wrapping around.

### Memory

`ft_printf()` does not allocate memory: it uses local variables, the `t_flag` struct, constant strings and a bounded call stack, so there is nothing to free. `malloc()` and `free()` are allowed by the subject but never called. Only a few `libft` functions are used (`ft_strlen` in the mandatory part, plus `ft_memset` and `ft_isdigit` in the bonus part); the full `libft` is archived inside `libftprintf.a` because the `Makefile` builds it as the subject asks.

### Known limits

- Most output is written one byte per `write()` call (literal characters, padding, digits), always through `ft_write_all()`. This is simple and gives consistent error handling, but it makes many system calls compared with the buffered original.
- Mandatory part: the total length is not checked against `INT_MAX`.
- The dispatch table lives in one function, so the Norm's 25-line limit caps it at about 13 conversions.
- Conversions outside `c s p d i u x X %` (for example `%f`, `%n`, length modifiers like `%ld`) are not supported and return `-1`.

## Project structure

```
.
├── Makefile
├── libft/            libft sources and Makefile
├── mandatory/
│   ├── ft_printf.h
│   ├── ft_printf.c           ft_printf() and the conversion dispatcher
│   ├── ft_print_text.c       %c, %s, %%
│   ├── ft_print_num.c        %d, %i, %u, %x, %X, %p
│   └── ft_printf_utils.c     recursive base conversion, signed integers
└── bonus/
    ├── ft_printf_bonus.h
    ├── ft_printf_bonus.c             ft_printf() and the conversion dispatcher
    ├── ft_parse_flags_bonus.c        width and precision parsing
    ├── ft_parse_flags_utils_bonus.c  flag characters, numbers, normalization
    ├── ft_print_text_bonus.c         %c, %s, %% and padded output
    ├── ft_print_num_bonus.c          %d, %i, %u, %x, %X, %p
    ├── ft_get_prefix_bonus.c         sign, alternate-form and pointer prefixes
    ├── ft_print_num_utils_bonus.c    number layout (digits, zeros, spaces)
    └── ft_printf_utils_bonus.c       ft_write_all, padding and ft_strnlen
```

The build writes its objects to `objs/mandatory/` and `objs/bonus/`, so the mandatory and bonus objects never mix.

## Testing

I checked the project with the following:

- `norminette` 3.3.60: no errors in `mandatory/`, `bonus/` and `libft/`.
- Comparison of output and return value with the glibc `printf()`: a list of mandatory cases (`INT_MIN`, `UINT_MAX`, `NULL` pointers and strings, a 5000-character string, mixed formats), and for the bonus part every combination of the flags `-0+ #`, widths (including `*`), precisions (including `.*`) over all conversions, with edge values.
- `valgrind` (mandatory part, and a reduced set of bonus cases) and AddressSanitizer plus UndefinedBehaviorSanitizer (mandatory and bonus parts) without errors.
- Error paths: a closed `stdout`, a `NULL` format and a lone `%` return `-1` without crashing.

The comparison program is an ad-hoc harness and is not part of the submission.

## Resources

### Documentation and references

- `man 3 printf`, `man 2 write` and `man 3 stdarg` - behavior and return values of `printf()`, the `write()` system call and variable arguments.
- [cppreference: `printf`, `fprintf`, `sprintf`, `snprintf`](https://cppreference.com/c/io/fprintf) - flags, width, precision, conversion specifiers and the return value.
- The 42 project subject (ft_printf, version 12.1) and the 42 Norm - requirements, allowed functions, and code style rules.
- [Variadic Functions in C (GeeksforGeeks)](https://www.geeksforgeeks.org/c/variadic-functions-in-c/) - how `va_list`, `va_start`, `va_arg` and `va_end` work.
- [Makefile Tutorial](https://makefiletutorial.com/) - used to learn the Makefile techniques in this project.
- [`stdint.h` (IBM documentation)](https://www.ibm.com/docs/pt-br/i/7.5.0?topic=files-stdinth) - fixed-width integer types such as `uintptr_t` and `uintmax_t`.

### AI usage

I used Claude (Anthropic) in the following ways:

- **Tutor for concepts.** I used it to understand the concepts behind the project.
- **Review and testing.** After the code was written, I asked Claude to review it. It checked the Norm with `norminette`, compared the output and return values with the glibc `printf()` over the mandatory cases and the bonus flag, width and precision combinations, ran `valgrind` and the sanitizers, and gave design feedback on readability and on how easy it would be to add new conversions.
- **Refactor.** After the review, Claude wrote the readability refactor, which I asked for: the `t_conv` dispatch table with a common handler signature, a single `ft_write_all()` output function, the split of the number layout and of the prefix selection into smaller functions, and renames and named constants. I tested the result and kept the behavior unchanged.
- **Makefile.** The Makefile was adjusted with AI help so that I could learn new ways of writing one.
- **README.** This README was drafted with Claude, from the project's source code and the subject's README requirements.
