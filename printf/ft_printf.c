/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinis-d <mdinis-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 09:57:39 by trego             #+#    #+#             */
/*   Updated: 2026/11/24 16:19:08 by mdinis-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	dispatch(char conv, va_list *ap)
{
	if (conv == '%')
	{
		if (write(1, "%", 1) < 0)
			return (-1);
		return (1);
	}
	else if (conv == 'c')
		return (print_char(va_arg(*ap, int)));
	else if (conv == 's')
		return (print_str(va_arg(*ap, char *)));
	else if (conv == 'd' || conv == 'i')
		return (print_nbr(va_arg(*ap, int)));
	else if (conv == 'u')
		return (print_unsigned(va_arg(*ap, unsigned int)));
	else if (conv == 'x')
		return (print_hex(va_arg(*ap, unsigned int), 0));
	else if (conv == 'X')
		return (print_hex(va_arg(*ap, unsigned int), 1));
	else if (conv == 'p')
		return (print_ptr(va_arg(*ap, void *)));
	else if (conv == 'a')
		return (print_str("my awsome 42"));
	else
		return (0);
}

static int	process_format(const char *format, size_t *i,
	va_list *args, int *total)
{
	int	written;

	if (format[*i] == '%')
	{
		written = dispatch(format[++(*i)], args);
		if (written < 0)
			return (-1);
		*total += written;
	}
	else
	{
		if (write(1, &format[*i], 1) < 0)
			return (-1);
		(*total)++;
	}
	(*i)++;
	return (0);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	size_t	i;
	int		total;

	i = 0;
	total = 0;
	if (format == NULL)
		return (-1);
	va_start(args, format);
	while (format[i])
	{
		if (process_format(format, &i, &args, &total) < 0)
		{
			va_end(args);
			return (-1);
		}
	}
	va_end(args);
	return (total);
}
