*This project has been created as part of the 42 curriculum by mdinis-d.*

# ft_printf

## Description

The **ft_printf** project consists of recreating a simplified version of the standard C
`printf()` function. The objective is to build a static library named `libftprintf.a`
containing `ft_printf()`, which formats and writes data to the standard output.

The implementation supports the mandatory conversions:

- `%c`: prints a character.
- `%s`: prints a string. A null string pointer is displayed as `(null)`.
- `%p`: prints a pointer address in hexadecimal, prefixed with `0x`. A null pointer
  is displayed as `(nil)` on the target Linux environment.
- `%d` and `%i`: print a signed decimal integer.
- `%u`: prints an unsigned decimal integer.
- `%x` and `%X`: print an unsigned integer in hexadecimal, using lowercase or
  uppercase letters respectively.
- `%%`: prints a literal percent sign.

The function returns the number of characters written, or `-1` if a write operation
fails.

## Instructions

### Compilation

Run `make` at the root of the repository to compile the source files and create
`libftprintf.a`.

Available Makefile rules:

```sh
make        # Compile the library
make clean  # Remove object files
make fclean # Remove object files and the library
make re     # Rebuild the library
```

### Usage

Include `ft_printf.h` in the C source file and link the static library when compiling:

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("Hello %s! Number: %d\n", "42", 42);
    return (0);
}
```

For example, if the test program is named `main.c`:

```sh
cc -Wall -Wextra -Werror main.c -L. -lftprintf -o test
./test
```

Alternatively, link the archive directly:

```sh
cc -Wall -Wextra -Werror main.c libftprintf.a -o test
```

## Algorithm and Data Structure

### Format string parsing

The main function, `ft_printf()`, traverses the format string one character at a time
using the index `i`.

- When the current character is not `%`, it is written directly with `write()`, and
  the output count is increased.
- When `%` is found, the index advances to the conversion character.
- The `handle_format()` helper identifies the conversion and retrieves its matching
  argument with `va_arg()`.
- The selected printing function writes the converted value and returns the number
  of characters written. This value is added to the total result.
- If a write operation fails, the function returns `-1` after calling `va_end()`.

### Data Structure Choice

No additional data structures, such as arrays or linked lists, were required for this implementation.

The project uses:

- `va_list` to access the variable arguments passed to `ft_printf()`.
- An integer index (`i`) to navigate through the format string.
- Recursive function calls to convert decimal and hexadecimal numbers into their corresponding characters.

This approach was chosen because it keeps the implementation simple, avoids unnecessary memory allocation, and allows each conversion to be handled independently.

## Resources

- The 42 `ft_printf` subject.
- The C standard library documentation for `printf()`.
- The Linux manual.

### AI Usage

AI tools were used as a support resource during development to understand specific
C concepts, troubleshoot implementation problems, and identify errors in the code.
They were used to help investigate issues involving variadic arguments, recursive
number conversion, return-value counting, compilation and testing. The implementation
and final decisions were reviewed and adapted by the student.
