/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_hex.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinis-d <mdinis-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 11:27:15 by trego             #+#    #+#             */
/*   Updated: 2026/11/24 16:17:15 by mdinis-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static char	hex_digit(int rem, int uppercase)
{
	if (rem < 10)
		return (rem + '0');
	if (uppercase)
		return ('A' + rem - 10);
	return ('a' + rem - 10);
}

static int	write_hex_digit(int rem, int uppercase)
{
	char	c;

	c = hex_digit(rem, uppercase);
	if (write(1, &c, 1) < 0)
		return (-1);
	return (1);
}

int	print_hex(unsigned long n, int uppercase)
{
	int	counter;
	int	written;

	counter = 0;
	if (n >= 16)
	{
		counter = print_hex(n / 16, uppercase);
		if (counter < 0)
			return (-1);
	}
	written = write_hex_digit(n % 16, uppercase);
	if (written < 0)
		return (-1);
	return (counter + written);
}
