Custom printf

Description

This project is a custom implementation of the C standard library printf function. It was developed as part of the Holberton School curriculum.

The _printf function prints formatted output to standard output using a format string and a variable number of arguments.

Supported Specifiers

- %c: Prints a character.
- %s: Prints a string.
- %%: Prints a percent sign.
- %d: Prints a decimal integer.
- %i: Prints an integer.

If a string pointer is NULL, the function prints (null).

Compilation

The project is designed for Ubuntu 20.04 LTS and uses the GNU89 C standard.

Compile the source files with a test main function using:

    gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c

Usage

Include main.h in your C file.

Example:

    #include "main.h"

    int main(void)
    {
        _printf("Hello, %s!\n", "World");
        _printf("Character: %c\n", 'A');
        _printf("Number: %d\n", 42);
        _printf("Integer: %i\n", -15);
        _printf("Progress: 100%%\n");

        return (0);
    }

Project Requirements

- Written in C.
- Follows the Betty coding style.
- Uses write for output.
- Uses variadic functions from stdarg.h.
- Does not use global variables.
- Does not support flags, field width, precision, or length modifiers.

Project Files

- _printf.c: Contains the main printf function and format handling.
- print_number.c: Contains the functions used to print integers.
- main.h: Contains the function prototypes and header declarations.

Author

Lujain Alamil
