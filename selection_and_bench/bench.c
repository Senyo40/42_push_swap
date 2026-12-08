/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ragliga <ragliga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 11:49:05 by ragliga           #+#    #+#             */
/*   Updated: 2026/12/02 14:31:52 by ragliga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	total_operation(t_ops *ops)
{
	int	sum;

	sum = 0;
	ft_printf("[bench] sa  : %d\n", ops->sa);
	ft_printf("[bench] sb  : %d\n", ops->sb);
	ft_printf("[bench] ss  : %d\n", ops->ss);
	ft_printf("[bench] pa  : %d\n", ops->pa);
	ft_printf("[bench] pb  : %d\n", ops->pb);
	ft_printf("[bench] ra  : %d\n", ops->ra);
	ft_printf("[bench] rb  : %d\n", ops->rb);
	ft_printf("[bench] rr  : %d\n", ops->rr);
	ft_printf("[bench] rra : %d\n", ops->rra);
	ft_printf("[bench] rrb : %d\n", ops->rrb);
	ft_printf("[bench] rrr : %d\n", ops->rrr);
	sum = ops->sa + ops->sb + ops->ss + ops->pa + ops->pb + ops->ra + ops->rb
		+ ops->rr + ops->rra + ops->rrb + ops->rrr;
	return (sum);
}

char	*adaptive_strat(float d)
{
	char	*res;

	res = "";
	if (d < 0.20f)
		res = "Simple / O(n2)";
	else if (d < 0.50f)
		res = "Medium / O(nVn)";
	else
		res = "Complex / O(n log n)";
	return (res);
}

char	*strat(t_config *config, float d)
{
	char	*res;

	res = "";
	if (config->simple)
		res = "Simple O(n2)";
	else if (config->medium)
		res = "Medium O(nVn)";
	else if (config->complex)
		res = "Complex O(n log n)";
	else if (config->adaptive)
		res = adaptive_strat(d);
	return (res);
}

void	bench(t_ops *ops, float d, t_config *config)
{
	int		res;
	char	*strategy;

	res = total_operation(ops);
	strategy = strat(config, d);
	ft_printf("[bench] strategy: %s\n", strategy);
	ft_printf("[bench] disorder: %f%%\n", d * 100);
	ft_printf("[bench] Total operations: %d\n", res);
}
