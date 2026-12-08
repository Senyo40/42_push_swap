/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate_op.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ragliga <ragliga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 11:48:36 by ragliga           #+#    #+#             */
/*   Updated: 2026/12/02 14:33:58 by ragliga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	rra(t_program *p)
{
	int	last;
	int	i;

	if (p->a->size < 2)
		return ;
	last = p->a->data[p->a->size - 1];
	i = p->a->size - 1;
	while (i > 0)
	{
		p->a->data[i] = p->a->data[i - 1];
		i--;
	}
	p->a->data[0] = last;
	p->ops->rra++;
	write(1, "rra\n", 4);
}

void	rrb(t_program *p)
{
	int	last;
	int	i;

	if (p->b->size < 2)
		return ;
	last = p->b->data[p->b->size - 1];
	i = p->b->size - 1;
	while (i > 0)
	{
		p->b->data[i] = p->b->data[i - 1];
		i--;
	}
	p->b->data[0] = last;
	p->ops->rrb++;
	write(1, "rrb\n", 4);
}

void	rrr(t_program *p)
{
	int	last;
	int	i;

	if (p->a->size >= 2)
	{
		last = p->a->data[p->a->size - 1];
		i = p->a->size - 1;
		while (i > 0)
		{
			p->a->data[i] = p->a->data[i - 1];
			i--;
		}
		p->a->data[0] = last;
	}
	if (p->b->size >= 2)
	{
		last = p->b->data[p->b->size - 1];
		i = p->b->size - 1;
		while (i-- > 0)
			p->b->data[i + 1] = p->b->data[i];
		p->b->data[0] = last;
	}
	p->ops->rrr++;
	write(1, "rrr\n", 4);
}
