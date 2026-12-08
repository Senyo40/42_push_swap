/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ragliga <ragliga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 11:13:59 by ragliga           #+#    #+#             */
/*   Updated: 2026/11/30 12:15:09 by ragliga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

int	format_c(char c)
{
	return (write(2, &c, 1));
}

int	format_s(char *s)
{
	int	i;

	i = 0;
	if (s == NULL)
		return (write(2, "(null)", 6));
	while (s[i])
		i++;
	return (write(2, s, i));
}
