/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap_op.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ragliga <ragliga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 11:48:47 by ragliga           #+#    #+#             */
/*   Updated: 2026/12/01 10:00:59 by ragliga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	sa(t_program *p)
{
	int	tmp;

	if (p->a->size < 2)
		return ;
	tmp = p->a->data[0];
	p->a->data[0] = p->a->data[1];
	p->a->data[1] = tmp;
	p->ops->sa++;
	write(1, "sa\n", 3);
}

void	sb(t_program *p)
{
	int	tmp;

	if (p->b->size < 2)
		return ;
	tmp = p->b->data[0];
	p->b->data[0] = p->b->data[1];
	p->b->data[1] = tmp;
	p->ops->sb++;
	write(1, "sb\n", 3);
}

void	ss(t_program *p)
{
	int	tmp;

	if (p->a->size >= 2)
	{
		tmp = p->a->data[0];
		p->a->data[0] = p->a->data[1];
		p->a->data[1] = tmp;
	}
	if (p->b->size >= 2)
	{
		tmp = p->b->data[0];
		p->b->data[0] = p->b->data[1];
		p->b->data[1] = tmp;
	}
	p->ops->ss++;
	write(1, "ss\n", 3);
}
