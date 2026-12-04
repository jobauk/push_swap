/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   normalize.c                                        :+:    :+:            */
/*                                                     +:+                    */
/*   By: kivan-ei <kivan-ei@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/12/04 15:15:51 by kivan-ei      #+#    #+#                 */
/*   Updated: 2026/12/04 16:01:11 by kivan-ei      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include "stack.h"

void	print_stack(t_stack *stack);

static int	find_rank(t_stack *a, int value)
{
	size_t	i;
	int		rank;

	i = 0;
	rank = 0;
	while (i < a->len)
		if (stack_at(a, i++) < value)
			rank++;
	return (rank);
}

void	set_rank(t_stack *a, t_stack *b)
{
	size_t	i;

	i = 0;
	while (i < a->len)
	{
		stack_append(b, find_rank(a, a->data[i]));
		i++;
	}
	a->len = 0;
}
