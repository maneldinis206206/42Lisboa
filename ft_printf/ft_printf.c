/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinis-d <mdinis-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 17:59:07 by mdinis-d          #+#    #+#             */
/*   Updated: 2026/12/18 18:02:25 by mdinis-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	handle_format(char c, va_list args)
{
	if (c == 'c')
		return (print_char(va_arg(args, int)));
	else if (c == 's')
		return (print_string(va_arg(args, char *)));
	else if (c == 'i' || c == 'd')
		return (print_decimal(va_arg(args, int)));
	else if (c == 'x')
		return (print_hex(va_arg(args, unsigned int), 0));
	else if (c == 'X')
		return (print_hex(va_arg(args, unsigned int), 1));
	else if (c == '%')
		return (print_char('%'));
	else if (c == 'u')
		return (print_unsigned(va_arg(args, unsigned int)));
	else if (c == 'p')
		return (print_pointer(va_arg(args, void *)));
	return (0);
}

static int	process_char(const char *format, int i, va_list args)
{
	if (format[i] == '%')
	{
		if (format[i + 1] == '\0')
			return (0);
		return (handle_format(format[i + 1], args));
	}
	return (write(1, &format[i], 1));
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		i;
	int		count;
	int		result;

	i = 0;
	result = 0;
	va_start(args, format);
	while (format[i])
	{
		count = process_char(format, i, args);
		if (count < 0)
			return (va_end(args), -1);
		result += count;
		if (format[i] == '%')
			i++;
		i++;
	}
	va_end(args);
	return (result);
}
