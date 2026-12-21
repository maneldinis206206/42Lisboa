/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_pointer.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinis-d <mdinis-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 18:00:19 by mdinis-d          #+#    #+#             */
/*   Updated: 2026/12/21 00:09:13 by mdinis-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	print_pointer(void	*ptr)
{
	unsigned long	adress;
	int				num;

	if (ptr == NULL)
	{
		if (write(1, "(nil)", 5) < 0)
			return (-1);
		return (5);
	}
	adress = (unsigned long) ptr;
	if (write(1, "0x", 2) < 0)
		return (-1);
	num = print_hex(adress, 0);
	if (num < 0)
		return (-1);
	return (num + 2);
}
