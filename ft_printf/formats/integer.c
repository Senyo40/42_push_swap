/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   integer.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ragliga <ragliga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 11:23:55 by ragliga           #+#    #+#             */
/*   Updated: 2026/12/01 09:42:44 by ragliga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

int	format_d_i(int nb)
{
	return (ft_putnbr(nb));
}

int	format_u(unsigned int nb)
{
	return (ft_putnbr_u(nb));
}

static int	ft_putlong_simple(long n)
{
	int	len;
	int	ret;

	len = 0;
	if (n >= 10)
	{
		len = ft_putlong_simple(n / 10);
		if (len == -1)
			return (-1);
	}
	ret = ft_putchar((n % 10) + '0');
	if (ret == -1)
		return (-1);
	return (len + ret);
}

static int	ft_put_decimals(double n, int precision)
{
	int	count;
	int	digit;

	count = 0;
	while (precision--)
	{
		n *= 10;
		digit = (int)n;
		if (ft_putchar(digit + '0') == -1)
			return (-1);
		count++;
		n -= (double)digit;
	}
	return (count);
}

int	format_f(double n)
{
	int		count;
	int		ret;
	long	int_part;

	count = 0;
	if (n < 0)
	{
		if (ft_putchar('-') == -1)
			return (-1);
		count++;
		n = -n;
	}
	n += 0.005;
	int_part = (long)n;
	ret = ft_putlong_simple(int_part);
	if (ret == -1)
		return (-1);
	count += ret;
	if (ft_putchar('.') == -1)
		return (-1);
	ret = ft_put_decimals(n - (double)int_part, 2);
	if (ret == -1)
		return (-1);
	return (count + ret + 1);
}
