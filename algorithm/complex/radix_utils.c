/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ragliga <ragliga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 11:48:20 by ragliga           #+#    #+#             */
/*   Updated: 2026/11/25 11:48:22 by ragliga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

void	radix_ops(t_program *p, int n, int bit)
{
	int	i;

	i = 0;
	while (i < n)
	{
		if (((p->a->data[0] >> bit) & 1) == 0)
			pb(p);
		else
			ra(p);
		i++;
	}
	while (p->b->size > 0)
		pa(p);
}
