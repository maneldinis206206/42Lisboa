/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinis-d <mdinis-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 17:59:59 by mdinis-d          #+#    #+#             */
/*   Updated: 2026/12/18 17:59:59 by mdinis-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>
# include <stdlib.h>
# include <stddef.h>

int	print_char(int c);
int	print_decimal(int n);
int	print_hex(unsigned long n, int uppercase);
int	print_pointer(void	*ptr);
int	print_string(char	*str);
int	print_unsigned(unsigned int num);
int	ft_printf(const char *format, ...);

#endif