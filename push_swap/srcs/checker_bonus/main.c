/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/06/12 11:11:25 by malatini          #+#    #+#             */
/*   Updated: 2023/10/03 23:09:54 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <checker_bonus/checker_bonus.h>

int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] == s2[i] && s1[i] != '\0' && s2[i] != '\0')
		i++;
	return (s1[i] - s2[i]);
}

int	execute_read_action(char *action, t_mem *mem)
{
	if (!ft_strcmp(action, "rb"))
		rb(mem->b, 0, mem);
	else if (!ft_strcmp(action, "rr"))
		rr(mem->a, mem->b, 0, mem);
	else if (!ft_strcmp(action, "rra"))
		rra(mem->a, 0, mem);
	else if (!ft_strcmp(action, "rrb"))
		rrb(mem->b, 0, mem);
	else if (!ft_strcmp(action, "rrr"))
		rrr(mem->a, mem->b, 0, mem);
	else if (!ft_strcmp(action, "sa"))
		sa(mem->a, 0, mem);
	else if (!ft_strcmp(action, "sb"))
		sb(mem->b, 0, mem);
	else if (!ft_strcmp(action, "ss"))
		ss(mem->a, mem->b, 0, mem);
	else if (!ft_strcmp(action, "pa"))
		pa(mem->b, mem->a, 0, mem);
	else if (!ft_strcmp(action, "pb"))
		pb(mem->a, mem->b, 0, mem);
	else if (!ft_strcmp(action, "ra"))
		ra(mem->a, 0, mem);
	else
		error(mem);
	return (SUCCESS);
}

int	main(int argc, char **argv)
{
	t_mem	*mem;

	if (argc < 2)
		return (0);
	mem = init_mem();
	read_args(argc, argv, mem);
	read_actions(mem);
	if (is_empty_stack(mem->b) && is_sorted_stack(mem->a))
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
	free_all(mem);
	return (0);
}
