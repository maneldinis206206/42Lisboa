/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_unsigned.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinis-d <mdinis-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 18:00:34 by mdinis-d          #+#    #+#             */
/*   Updated: 2026/12/18 18:00:35 by mdinis-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	print_unsigned(unsigned int num)
{
	int		count;
	char	character;

	count = 0;
	if (num >= 10)
	{
		count = print_unsigned(num / 10);
		if (count < 0)
			return (-1);
	}
	character = num % 10 + '0';
	if (write(1, &character, 1) < 0)
		return (-1);
	return (count + 1);
}
