/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ragliga <ragliga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 11:47:41 by ragliga           #+#    #+#             */
/*   Updated: 2026/11/25 11:47:44 by ragliga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

void	bubble_sort(t_program *p)
{
	int	i;
	int	j;
	int	swapped;

	i = 0;
	while (i < p->a->size - 1)
	{
		swapped = 0;
		j = 0;
		while (j < p->a->size - 1)
		{
			if (p->a->data[0] > p->a->data[1])
			{
				sa(p);
				swapped = 1;
			}
			ra(p);
			j++;
		}
		ra(p);
		if (swapped == 0)
			return ;
		i++;
	}
}

void	bubble_sorting(t_program *p)
{
	if (p->a->size <= 3)
		sort_three(p);
	else if (p->a->size <= 5)
		sort_five(p);
	else
		bubble_sort(p);
}
