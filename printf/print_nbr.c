/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_nbr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trego <trego@student.42lisboa.com>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 10:47:04 by trego             #+#    #+#             */
/*   Updated: 2026/11/20 12:09:42 by trego            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	print_nbr(int n)
{
	long	nb;
	char	c;
	int		count;
	int		written;

	nb = n;
	count = 0;
	if (nb < 0)
	{
		if (write(1, "-", 1) < 0)
			return (-1);
		nb = -nb;
		count = 1;
	}
	if (nb >= 10)
	{
		written = print_nbr(nb / 10);
		if (written < 0)
			return (-1);
		count += written;
	}
	c = nb % 10 + '0';
	if (write(1, &c, 1) < 0)
		return (-1);
	return (count + 1);
}
