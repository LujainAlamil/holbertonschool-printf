
#include "main.h"

/**
 * print_unsigned_number - prints an unsigned integer
 * @n: number to print
 *
 * Return: number of characters printed, or -1 on error
 */
int print_unsigned_number(unsigned int n)
{
	char digit;
	int count;

	count = 0;

	if (n >= 10)
	{
		count = print_unsigned_number(n / 10);
		if (count == -1)
			return (-1);
	}

	digit = (n % 10) + '0';
	if (write(1, &digit, 1) != 1)
		return (-1);
	count++;

	return (count);
}

/**
 * print_number - prints an integer
 * @n: number to print
 *
 * Return: number of characters printed, or -1 on error
 */
int print_number(int n)
{
	unsigned int num;
	int count;

	count = 0;

	if (n < 0)
	{
		if (write(1, "-", 1) != 1)
			return (-1);
		count++;

		/*
		 * Avoid overflow when n is INT_MIN by negating n + 1 first.
		 */
		num = (unsigned int)(-(n + 1)) + 1;
	}
	else
	{
		num = (unsigned int)n;
	}

	count += print_unsigned_number(num);
	if (count < 0)
		return (-1);

	return (count);
}

