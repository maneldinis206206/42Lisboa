/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_unsigned.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trego <trego@student.42lisboa.com>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 11:05:18 by trego             #+#    #+#             */
/*   Updated: 2026/11/20 12:05:47 by trego            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	print_unsigned(unsigned int n)
{
	int		counter;
	char	car;

	counter = 0;
	if (n >= 10)
	{
		counter = print_unsigned(n / 10);
		if (counter < 0)
			return (-1);
	}
	car = n % 10 + '0';
	if (write(1, &car, 1) < 0)
		return (-1);
	counter++;
	return (counter);
}
