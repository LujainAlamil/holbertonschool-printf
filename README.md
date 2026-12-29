# Custom Printf

## Description

This project is a custom implementation of the C standard library `printf` function, developed as part of the Holberton School curriculum.

The `_printf` function produces formatted output to standard output (`stdout)` using a format string and variadic arguments.

## Supported Conversion Specifiers

| Specifier | Description |
|---|---|
| `%c` | Prints a character. |
| `%s` | Prints a string. |
| `%%` | Prints a percent sign. |
| `%d` | Prints a signed decimal integer. |
| `%i` | Prints a signed integer. |

A NULL string pointer is handled by printing `(null)`.

## Compilation

Compile the source files using:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c
```

The project is designed for Ubuntu 20.04 LTS.

## Usage

Include the project header:

```c
#include "main.h"
```

Example:

```c
_printf("Hello, %s!\n", "World");
_printf("Character: %c\n", 'A');
_printf("Number: %d\n", 42);
_printf("Integer: %i\n", -15);
_printf("Progress: 100%%\n");
```

Output:

```text
Hello, World!
Character: A
Number: 42
Integer: -15
Progress: 100%
```

## Requirements and Constraints

- Written in C using the GNU89 standard.
- Follows the Betty coding style.
- Uses `write` for standard output.
- Uses variadic functions from `stdarg.h`.
- Does not use global variables.
- Contains no more than five functions per source file.
- All function prototypes are declared in `main.h`.
- Does not support flags, field width, precision, or length modifiers.

## Testing

The implementation can be tested by comparing its output and return values with the standard C library `printf`.

Suggested test cases include:
- Ordinary strings and characters.
- Signed positive and negative integers.
- Percent sign conversion.
- NULL string pointers.
- Integer boundary values.

## Files

- `_printf.c`: Main formatting function and conversion handling.
- `print_number.c`: Signed and unsigned integer printing functions.
- `main.h`: Function prototypes and header declarations.

## Author

Lujain Alamil
