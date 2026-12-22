/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_stack.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/06/02 16:35:58 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 15:07:27 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <common/common.h>

void	push_other_stack(t_stack *one, t_stack *two)
{
	t_s_elem	*elem;

	if (is_empty_stack(one))
		return ;
	elem = one->first;
	one->first = elem->next;
	elem->next = two->first;
	two->first = elem;
}

void	push_end(t_stack *sta, int x, t_mem *mem)
{
	t_s_elem	**link;
	t_s_elem	*elem;

	link = &sta->first;
	while (*link)
	{
		if ((*link)->value == x)
			error(mem);
		link = &(*link)->next;
	}
	elem = malloc(sizeof(*elem));
	if (!elem)
		error(mem);
	elem->value = x;
	elem->keep = false;
	elem->t_i = 0;
	elem->next = NULL;
	*link = elem;
}

void	pa(t_stack *one, t_stack *two, int print_option, t_mem *mem)
{
	if (is_empty_stack(one))
		return ;
	push_other_stack(one, two);
	if (print_option == 1)
		write(1, "pa\n", 3);
	mem->action_count++;
}

void	pb(t_stack *one, t_stack *two, int print_option, t_mem *mem)
{
	if (is_empty_stack(one))
		return ;
	push_other_stack(one, two);
	if (print_option == 1)
		write(1, "pb\n", 3);
	mem->action_count++;
}
