/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_op.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ragliga <ragliga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 11:48:31 by ragliga           #+#    #+#             */
/*   Updated: 2026/12/01 10:01:29 by ragliga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	pa(t_program *p)
{
	int	i;

	if (p->b->size == 0)
		return ;
	i = p->a->size;
	while (i > 0)
	{
		p->a->data[i] = p->a->data[i - 1];
		i--;
	}
	p->a->data[0] = p->b->data[0];
	p->a->size++;
	i = 0;
	while (i < p->b->size - 1)
	{
		p->b->data[i] = p->b->data[i + 1];
		i++;
	}
	p->b->size--;
	p->ops->pa++;
	write(1, "pa\n", 3);
}

void	pb(t_program *p)
{
	int	i;

	if (p->a->size == 0)
		return ;
	i = p->b->size;
	while (i > 0)
	{
		p->b->data[i] = p->b->data[i - 1];
		i--;
	}
	p->b->data[0] = p->a->data[0];
	p->b->size++;
	i = 0;
	while (i < p->a->size - 1)
	{
		p->a->data[i] = p->a->data[i + 1];
		i++;
	}
	p->a->size--;
	p->ops->pb++;
	write(1, "pb\n", 3);
}
