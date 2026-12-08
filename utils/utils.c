/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ragliga <ragliga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 11:49:33 by ragliga           #+#    #+#             */
/*   Updated: 2026/11/25 11:49:35 by ragliga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	innit_stack_b(t_stack *a, t_stack *b, int size)
{
	b->data = malloc(sizeof(int) * size);
	if (!b->data)
		free_all(NULL, a);
	b->size = 0;
}
