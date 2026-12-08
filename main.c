/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ragliga <ragliga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 11:45:21 by ragliga           #+#    #+#             */
/*   Updated: 2026/12/01 09:37:38 by ragliga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int ac, char **av)
{
	t_stack		a;
	t_stack		b;
	t_ops		ops;
	t_config	config;
	t_program	p;

	(void)ac;
	config = parser(av, &a);
	p.a = &a;
	p.b = &b;
	p.ops = &ops;
	p.config = &config;
	innit_ops(&ops);
	innit_stack_b(&a, &b, a.size);
	if (is_sorted(&a) != 1)
		set_config(&p, disorder(a.data, a.size));
	free(b.data);
	free(a.data);
	return (0);
}
