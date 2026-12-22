/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   common.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/06/12 11:31:47 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 15:12:05 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef COMMON_H
# define COMMON_H
# define SUCCESS 1
# define ERROR 0
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdbool.h>
# include <limits.h>

typedef struct s_s_element
{
	int					value;
	bool				keep;
	int					t_i;
	struct s_s_element	*next;
}						t_s_elem;

typedef struct s_stack
{
	t_s_elem	*first;
}				t_stack;

typedef struct s_mem
{
	t_stack	*a;
	t_stack	*b;
	int		max;
	int		action_count;
	int		maxsize;
}			t_mem;

typedef struct s_params
{
	t_s_elem	*elem;
	t_s_elem	*best;
	int			min_move;
	int			min_a;
	int			min_b;
}				t_params;

int			stack_length(t_stack *sta);
bool		is_empty_stack(t_stack *sta);
t_mem		*init_mem(void);
long		push_atoi(char *str, t_mem *mem);
void		swap_ab(t_stack *sta);
void		sa(t_stack *a, int print_option, t_mem *mem);
void		sb(t_stack *b, int print_option, t_mem *mem);
void		ss(t_stack *a, t_stack *b, int print_option, t_mem *mem);
void		pa(t_stack *a, t_stack *b, int print_option, t_mem *mem);
void		push_other_stack(t_stack *one, t_stack *two);
void		pb(t_stack *a, t_stack *b, int print_option, t_mem *mem);
void		rotate_stack(t_stack *sta);
void		ra(t_stack *a, int print_option, t_mem *mem);
void		rb(t_stack *b, int print_option, t_mem *mem);
void		rr(t_stack *a, t_stack *b, int print_option, t_mem *mem);
void		reverse_rotate(t_stack *sta);
void		rra(t_stack *a, int print_option, t_mem *mem);
void		rrb(t_stack *b, int print_option, t_mem *mem);
void		rrr(t_stack *a, t_stack *b, int print_option, t_mem *mem);
int			find_duplicate_small(t_stack *a);
int			is_sorted_stack(t_stack *a);
int			min(int x, int y);
int			max(int x, int y);
int			is_on_top(t_stack *a, int x);
int			where_middle(t_stack *a, int value);
t_s_elem	*last_element(t_stack *sta);
int			read_args(int argc, char **argv, t_mem *mem);
void		push_end(t_stack *sta, int x, t_mem *mem);
void		free_stack(t_stack *sta);
void		error(t_mem *mem);
void		free_all(t_mem *mem);
#endif
