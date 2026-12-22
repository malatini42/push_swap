/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils3.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/06/11 10:05:11 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 15:11:06 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <common/common.h>

int	abs_value(int x)
{
	if (x < 0)
		return (-x);
	return (x);
}

t_params	init_params(t_mem *mem)
{
	t_params	params;

	params.elem = mem->b->first;
	params.best = NULL;
	params.min_a = 0;
	params.min_b = 0;
	params.min_move = INT_MAX;
	return (params);
}
