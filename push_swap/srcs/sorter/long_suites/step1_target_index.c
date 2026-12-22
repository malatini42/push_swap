/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   step1_target_index.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/06/09 09:11:07 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 15:12:55 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sorter/sorter.h>

void	set_target_index(t_stack *sta)
{
	t_s_elem	*elem;
	t_s_elem	*other;

	elem = sta->first;
	while (elem)
	{
		elem->t_i = 0;
		other = sta->first;
		while (other)
		{
			if (other->value < elem->value)
				elem->t_i++;
			other = other->next;
		}
		elem = elem->next;
	}
}
