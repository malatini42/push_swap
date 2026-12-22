/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user42 <user42@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/05/29 14:08:56 by user42            #+#    #+#             */
/*   Updated: 2021/06/18 11:13:25 by user42           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <common/common.h>

int	ft_isdigit(int c)
{
	return (c >= '0' && c <= '9');
}

long	push_atoi(char *str, t_mem *mem)
{
	long long	result;
	long long	limit;
	int			sign;

	sign = 1;
	if (*str == '-')
		sign = -1;
	if (*str == '-' || *str == '+')
		str++;
	if (!ft_isdigit(*str))
		error(mem);
	limit = INT_MAX;
	if (sign < 0)
		limit = -(long long)INT_MIN;
	result = 0;
	while (ft_isdigit(*str))
	{
		if (result > (limit - (*str - '0')) / 10)
			error(mem);
		result = result * 10 + (*str++ - '0');
	}
	if (*str && *str != ' ')
		error(mem);
	return (result * sign);
}
