/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   step3_find_shortest_action.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/06/10 18:32:02 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 15:13:29 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sorter/sorter.h>

int	optimize_actions(int a, int b)
{
	if ((a > 0 && b > 0) || (a < 0 && b < 0))
		return (max(abs_value(a), abs_value(b)));
	return (abs_value(a) + abs_value(b));
}

static int	where_to_insert(t_stack *a, int x)
{
	t_s_elem	*prev;
	t_s_elem	*next;
	int			i;

	prev = a->first;
	i = 1;
	while (prev->next)
	{
		next = prev->next;
		if ((prev->t_i < x && x < next->t_i)
			|| (prev->t_i > next->t_i && (x < next->t_i || x > prev->t_i)))
			return (i);
		prev = next;
		i++;
	}
	return (0);
}

static void	consider(t_params *params, int a, int b)
{
	int	cost;

	cost = optimize_actions(a, b);
	if (cost < params->min_move)
	{
		params->min_move = cost;
		params->best = params->elem;
		params->min_a = a;
		params->min_b = b;
	}
}

t_s_elem	*evaluate_actions(t_mem *mem, t_params *params)
{
	int	len_a;
	int	len_b;
	int	a;
	int	b;

	len_a = stack_length(mem->a);
	len_b = stack_length(mem->b);
	b = 0;
	params->min_move = INT_MAX;
	while (params->elem && params->min_move)
	{
		if (min(b, len_b - b) < params->min_move)
		{
			a = where_to_insert(mem->a, params->elem->t_i);
			consider(params, a, b);
			consider(params, a - len_a, b - len_b);
			consider(params, a - len_a, b);
			consider(params, a, b - len_b);
		}
		params->elem = params->elem->next;
		b++;
	}
	return (params->best);
}
