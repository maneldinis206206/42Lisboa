/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trego <trego@student.42lisboa.com>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 09:54:10 by trego             #+#    #+#             */
/*   Updated: 2026/11/20 09:01:54 by trego            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>
# include <stdlib.h>
# include <stddef.h>

int	ft_printf(const char *format, ...);
int	print_char(int c);
int	print_str(char *s);
int	print_unsigned(unsigned int n);
int	print_hex(unsigned long n, int uppercase);
int	print_nbr(int n);
int	print_ptr(void *p);

#endif