/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_actions.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/06/12 11:11:25 by malatini          #+#    #+#             */
/*   Updated: 2023/10/03 23:09:54 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <checker_bonus/checker_bonus.h>

static void	consume(char byte, char *op, int *length, t_mem *mem)
{
	if (byte == '\n')
	{
		op[*length] = '\0';
		execute_read_action(op, mem);
		*length = 0;
	}
	else if (!byte || *length == 3)
		error(mem);
	else
		op[(*length)++] = byte;
}

void	read_actions(t_mem *mem)
{
	char	buffer[1024];
	char	op[4];
	int		length;
	ssize_t	count;
	ssize_t	i;

	length = 0;
	while (1)
	{
		count = read(STDIN_FILENO, buffer, sizeof(buffer));
		if (count < 0 && errno == EINTR)
			continue ;
		if (count <= 0)
			break ;
		i = 0;
		while (i < count)
			consume(buffer[i++], op, &length, mem);
	}
	if (count < 0 || length)
		error(mem);
}
