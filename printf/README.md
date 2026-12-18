*This project has been created as part of the 42 curriculum by trego.*

# ft_printf

## Description

**ft_printf** is a 42 project whose goal is to recode `printf()` from the C
standard library. The result is a static library, `libftprintf.a`.

Like the original, the function writes the format string to the standard
output, replaces each conversion with the matching argument, and returns the
number of characters printed.

The project is an introduction to **variadic functions** (`<stdarg.h>`): a
function that receives an unknown number of arguments of different types, and
has to work out from the format string how many to read and how to read each
one. It also practices number-to-text conversion in several bases and strict
memory and Norm discipline.

### Supported conversions

| Conversion | Prints |
|---|---|
| `%c` | a single character |
| `%s` | a string |
| `%p` | a `void *` pointer in hexadecimal |
| `%d` | a signed decimal number |
| `%i` | a signed integer in base 10 |
| `%u` | an unsigned decimal number |
| `%x` | an unsigned number in lowercase hexadecimal |
| `%X` | an unsigned number in uppercase hexadecimal |
| `%%` | a percent sign |

The output and the return value are meant to match the original `printf`. As
the subject requires, the buffer management of the original is **not**
implemented.

## Instructions

### Requirements

- a C compiler (`cc`) and `make`
- optional: `norminette` (style check) and `valgrind` (memory check)

### Compilation

From the root of the repository:

```sh
make          # builds libftprintf.a
make clean    # removes the object files
make fclean   # removes the object files and libftprintf.a
make re       # fclean, then all
```

The library is built with `ar` and sits at the root of the repository. Every
file is compiled with `cc -Wall -Wextra -Werror`, and nothing is rebuilt when
nothing has changed.

### Using the library

Include the header and link against `libftprintf.a`:

```c
#include "ft_printf.h"

int	main(void)
{
	int	n;

	n = ft_printf("%s has %d characters, address %p\n", "hello", 5, "hello");
	ft_printf("returned %d\n", n);
	return (0);
}
```

```sh
cc main.c libftprintf.a -o demo
./demo
```

### Checking the code

```sh
norminette *.c *.h                       # style (the Norm)
valgrind --leak-check=full ./demo        # leaks and invalid accesses
```

To check the behavior, run the same format through `printf` and `ft_printf`
and compare both the output and the return value.

### Project structure

```
.
├── Makefile
├── README.md
├── ft_printf.h        # prototypes of ft_printf and of the helpers
├── ft_printf.c        # ft_printf and the conversion dispatcher
├── print_char.c       # %c
├── print_str.c        # %s
├── print_nbr.c        # %d and %i
├── print_unsigned.c   # %u
├── print_hex.c        # %x and %X
└── print_ptr.c        # %p
```

## Library description

| Function | Prototype | Description |
|---|---|---|
| `ft_printf` | `int ft_printf(const char *format, ...)` | Walks the format string, prints text and conversions, returns the number of characters printed. |
| `dispatch` (`static`) | `int dispatch(char conv, va_list *ap)` | Reads the argument that the conversion needs and calls the matching helper. |
| `print_char` | `int print_char(int c)` | Writes one character. |
| `print_str` | `int print_str(char *s)` | Writes a string, or `(null)` if the pointer is `NULL`. |
| `print_nbr` | `int print_nbr(int n)` | Writes a signed decimal number, including `INT_MIN`. |
| `print_unsigned` | `int print_unsigned(unsigned int n)` | Writes an unsigned decimal number. |
| `print_hex` | `int print_hex(unsigned long n, int uppercase)` | Writes a number in base 16, in lowercase or uppercase. |
| `print_ptr` | `int print_ptr(void *p)` | Writes `0x` followed by the address in lowercase hexadecimal, or `(nil)` if the pointer is `NULL`. |

Every helper returns **the number of characters it wrote**.

### Behaviors matched with the original

- `%s` with `NULL` prints `(null)`.
- `%p` with `NULL` prints `(nil)` (the behavior of glibc on Linux).
- `%c` with `0` writes a NUL byte and counts as one character.
- `%d` and `%i` handle `INT_MIN`.
- `%u`, `%x` and `%X` read their argument as `unsigned int`, so `-1` prints as
  `4294967295` and `ffffffff`.

## Algorithm and data structure

### The algorithm

`ft_printf` makes **one pass** over the format string, from the first
character to the terminating `'\0'`:

1. A character that is not `%` is written as it is.
2. A `%` makes the loop look at the next character, the conversion, and hand
   it to `dispatch`.
3. `dispatch` reads the argument that the conversion needs and calls the
   helper for that conversion.
4. Each helper returns how many characters it wrote, and that number is added
   to a running total, which `ft_printf` returns at the end.

Justification of the choices:

- **One pass, no backtracking.** The format string has to be read once, in
  order, because each conversion consumes the next argument. The cost is
  linear in the length of the output.
- **The dispatcher reads the argument, and the helper only receives a value.**
  The helpers know nothing about `va_list`, which keeps them small and easy to
  test on their own.
- **Helpers return a count instead of using a global counter.** The total is
  just a sum of returned values. No global variable is needed, and the same
  helpers work no matter where they are called from.
- **Numbers are printed recursively.** The digits of a number come out
  last-first when they are peeled off with `% base`, but have to be printed
  first-first. Printing the leading digits with a recursive call before
  writing the last one gives the right order with no buffer and no reversal.
  The depth is at most 11 for a decimal `int` and 16 for a 64-bit hexadecimal
  value, so the stack use is negligible. The trade-off is one `write` per
  character, which is slower than a buffered output, but the subject asks not
  to implement the buffer management of the original.
- **Signed values go through a `long`.** `INT_MIN` cannot be negated as an
  `int`, so `print_nbr` negates a `long` copy instead of relying on overflow.
- **`print_hex` takes an `unsigned long`.** A pointer is 64 bits wide on the
  target platform, and an `unsigned int` argument widens to `unsigned long`
  without loss, so one helper serves `%x`, `%X` and `%p`.

### The data structure

The mandatory part needs no custom structure. The only one involved is the
`va_list` from `<stdarg.h>`, which works as a cursor over the extra arguments:
`va_start` places it after the last named parameter, each `va_arg` returns the
current argument and moves it forward, and `va_end` releases it.

It is declared in `ft_printf` and passed to `dispatch` **by pointer**
(`va_list *`). That way every conversion moves the same cursor, and the next
conversion reads the next argument. Passing a `va_list` by value to another
function leaves the caller's copy in an indeterminate state according to the
C standard, so the pointer is the safe choice.

## Resources

### References

- `man 3 printf`, `man 3 stdarg` and `man 2 write`:
  <https://man7.org/linux/man-pages/>
- C reference, variadic functions:
  <https://en.cppreference.com/w/c/variadic>
- C reference, `printf` and its conversions:
  <https://en.cppreference.com/w/c/io/fprintf>
- The 42 Norm and `norminette`: <https://github.com/42School/norminette>
- Valgrind manual: <https://valgrind.org/docs/manual/manual.html>

### Use of AI

I used Claude and Copilot for the following tasks:

- **Learning concepts**: explanations of variadic functions and the
  `va_list` / `va_start` / `va_arg` / `va_end` tools, of passing a `va_list` to
  another function, and of the types each conversion has to read.
- **Planning**: a suggested order of work (plain text, then `%c`, `%s` and
  `%%`, then the numbers, then `%p`) and test cases with the expected output.
- **Code review and debugging**: I wrote the functions and pasted them for
  review; the assistant pointed out bugs (wrong variable names, missing
  returns, miscounted return values, type mismatches) and Norm issues, and
  helped read compiler errors. if i ran out of tokens on claude id switch to copilot for some extra explanations on variadic functions.
- **Project files**: the Makefile was reviewed with its help, and this README
  was drafted with it. althought i changed some lines if it used wording/language i dont particularly like

I tested the library against the real `printf`, comparing both the output and
the return value, and I can try my best to explain every function in this repository