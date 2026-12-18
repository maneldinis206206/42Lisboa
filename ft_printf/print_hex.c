/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_hex.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinis-d <mdinis-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 18:00:16 by mdinis-d          #+#    #+#             */
/*   Updated: 2026/12/18 18:00:17 by mdinis-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	print_hex(unsigned long n, int uppercase)
{
	char	*character;
	int		count;
	int		hex;

	if (uppercase)
		character = "0123456789ABCDEF";
	else
		character = "0123456789abcdef";
	if (n < 16)
	{
		if (write(1, &character[n], 1) < 0)
			return (-1);
		return (1);
	}
	if (n >= 16)
	{
		count = print_hex(n / 16, uppercase);
		if (count < 0)
			return (-1);
	}
	hex = n % 16;
	if (write(1, &character[hex], 1) < 0)
		return (-1);
	return (count + 1);
}
