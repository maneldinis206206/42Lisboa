/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_decimal.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinis-d <mdinis-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 18:00:12 by mdinis-d          #+#    #+#             */
/*   Updated: 2026/12/18 18:00:13 by mdinis-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	print_decimal(int n)
{
	long	num;
	int		count;
	char	character;
	int		sign;

	sign = 0;
	count = 0;
	num = n;
	if (num < 0)
	{
		if (write(1, "-", 1) < 0)
			return (-1);
		sign = 1;
		num = -num;
	}
	if (num >= 10)
	{
		count = print_decimal(num / 10);
		if (count < 0)
			return (-1);
	}
	character = num % 10 + '0';
	if (write(1, &character, 1) < 0)
		return (-1);
	return (count + 1 + sign);
}
