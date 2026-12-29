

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
		if (format[i] != '%')
		{
			if (write(1, &format[i], 1) != 1)
			{
				va_end(args);
				return (-1);
			}
			count++;
			continue;
		}
		if (format[i + 1] == '\0')
		{
			if (write(1, "%", 1) != 1)
			{
				va_end(args);
				return (-1);
			}
			count++;
			break;
		}
		result = handle_format(format[++i], args);
		if (result == -1)
		{
			va_end(args);
			return (-1);
		}
		count += result;
	}

	va_end(args);
	return (count);
}


