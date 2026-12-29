
#include "main.h"

/**
 * print_string - prints a string
 * @str: string to print
 *
 * Return: number of characters printed, or -1 on error
 */
int print_string(char *str)
{
	int count = 0;

	if (str == NULL)
		str = "(null)";

	while (*str)
	{
		if (write(1, str, 1) != 1)
			return (-1);
		count++;
		str++;
	}

	return (count);
}

/**
 * handle_format - handles format specifiers
 * @format: format character
 * @args: arguments list
 *
 * Return: number of characters printed, or -1 on error
 */
int handle_format(char format, va_list args)
{
	char c;
	int num;

	if (format == 'c')
	{
		c = va_arg(args, int);
		if (write(1, &c, 1) != 1)
			return (-1);
		return (1);
	}
	if (format == 's')
		return (print_string(va_arg(args, char *)));
	if (format == 'd' || format == 'i')
	{
		num = va_arg(args, int);
		return (print_number(num));
	}
	if (format == '%')
	{
		if (write(1, "%", 1) != 1)
			return (-1);
		return (1);
	}

	if (write(1, "%", 1) != 1)
		return (-1);
	if (write(1, &format, 1) != 1)
		return (-1);

	return (2);
}

/**
 * _printf - produces output according to a format
 * @format: format string
 *
 * Return: number of characters printed, or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i, count, result;

	if (format == NULL)
		return (-1);

	va_start(args, format);
	count = 0;

	for (i = 0; format[i] != '\0'; i++)
	{
		if (format[i] == '%')
		{
			i++;
			if (format[i] == '\0')
			{
				if (write(1, "%", 1) != 1)
				{
					va_end(args);
					return (-1);
				}
				count++;
				break;
			}
			result = handle_format(format[i], args);
			if (result == -1)
			{
				va_end(args);
				return (-1);
			}
			count += result;
		}
		else
		{
			if (write(1, &format[i], 1) != 1)
			{
				va_end(args);
				return (-1);
			}
			count++;
		}
	}

	va_end(args);
	return (count);
}

