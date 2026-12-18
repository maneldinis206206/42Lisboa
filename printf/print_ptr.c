/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_ptr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trego <trego@student.42lisboa.com>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 10:22:23 by trego             #+#    #+#             */
/*   Updated: 2026/11/20 12:05:49 by trego            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	print_ptr(void *p)
{
	unsigned long	n;
	int				hex;

	if (p == NULL)
	{
		if (write(1, "(nil)", 5) < 0)
			return (-1);
		return (5);
	}
	n = (unsigned long)p;
	if (write(1, "0x", 2) < 0)
		return (-1);
	hex = print_hex(n, 0);
	if (hex < 0)
		return (-1);
	return (2 + hex);
}
