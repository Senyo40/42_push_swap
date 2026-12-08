/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ragliga <ragliga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 11:49:02 by ragliga           #+#    #+#             */
/*   Updated: 2026/12/01 10:18:14 by ragliga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	cout_total_number(char **av, int k)
{
	int		count;
	int		total;
	char	**split;

	count = 0;
	total = 0;
	while (av[k])
	{
		count = 0;
		split = ft_split(av[k], ' ');
		if (!split)
			error_exit();
		while (split[count])
			count++;
		total += count;
		free_split(split);
		if (count == 0)
			error_exit();
		k++;
	}
	return (total);
}

void	validate(char **split2, t_stack *a)
{
	int		count;
	long	value;

	count = 0;
	while (split2[count])
	{
		if (!is_valid_num(split2[count]))
			free_all(split2, a);
		value = ft_atol(split2[count]);
		if (value < INT_MIN || value > INT_MAX)
			free_all(split2, a);
		if (is_dup(a, (int)value))
			free_all(split2, a);
		push_value_to_a(a, (int)value);
		count++;
	}
}

void	validate_and_build(char **av, t_stack *a, int i)
{
	char	**split2;

	while (av[i])
	{
		split2 = ft_split(av[i], ' ');
		if (!split2)
			free_all(NULL, a);
		validate(split2, a);
		free_split(split2);
		i++;
	}
}

t_config	parser(char **av, t_stack *a)
{
	int			i;
	int			k;
	int			total;
	t_config	config;

	config.simple = 0;
	config.medium = 0;
	config.complex = 0;
	config.adaptive = 0;
	config.bench = 0;
	i = check_flags(av, &config);
	k = i;
	total = cout_total_number(av, k);
	if (total == 0)
		exit(0);
	a->data = malloc(sizeof(int) * total);
	if (!a->data)
		error_exit();
	a->size = 0;
	if (!config.simple && !config.medium && !config.complex
		&& !config.adaptive)
		config.adaptive = 1;
	validate_and_build(av, a, i);
	return (config);
}
