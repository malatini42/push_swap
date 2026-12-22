/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user42 <user42@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/05/29 11:07:13 by user42            #+#    #+#             */
/*   Updated: 2021/06/18 11:28:32 by user42           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sorter/sorter.h>

void	algorithm(t_mem *mem)
{
	t_params	params;

	params = init_params(mem);
	set_target_index(mem->a);
	set_keep(mem);
	push_keep_false_b(mem);
	while (!is_empty_stack(mem->b))
	{
		params.elem = mem->b->first;
		evaluate_actions(mem, &params);
		sort(mem, &params);
	}
	if (!(is_on_top(mem->a, smallest(mem->a))))
		bring_to_top(mem->a, smallest(mem->a), mem);
	if (is_empty_stack(mem->a))
		error(mem);
	free_all(mem);
}

int	main(int argc, char **argv)
{
	t_mem	*mem;
	int		red_args;

	mem = init_mem();
	if (argc >= 2)
	{
		red_args = read_args(argc, argv, mem);
		if (is_empty_stack(mem->a))
			error(mem);
		if (is_sorted_stack(mem->a))
			free_all(mem);
		if (red_args <= 5)
			small_cases(mem->a, mem->b, mem);
		else
			algorithm(mem);
	}
	free_all(mem);
	return (0);
}
