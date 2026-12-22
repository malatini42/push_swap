/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/06/02 15:09:51 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 15:09:53 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <common/common.h>

void	free_stack(t_stack *sta)
{
	t_s_elem	*elem;

	elem = sta->first;
	while (elem)
	{
		sta->first = sta->first->next;
		free(elem);
		elem = NULL;
		elem = sta->first;
	}
	free(sta);
	sta = NULL;
	return ;
}

static void	release(t_mem *mem)
{
	free_stack(mem->a);
	free_stack(mem->b);
	free(mem);
}

void	free_all(t_mem *mem)
{
	release(mem);
	exit(EXIT_SUCCESS);
}

void	error(t_mem *mem)
{
	write(2, "Error\n", 6);
	release(mem);
	exit(EXIT_FAILURE);
}
