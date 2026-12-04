/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   reverse_rotate.c                                   :+:    :+:            */
/*                                                     +:+                    */
/*   By: kivan-ei <kivan-ei@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/10/29 15:25:43 by kivan-ei      #+#    #+#                 */
/*   Updated: 2026/12/04 00:10:57 by jaukes        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include "stack.h"
#include "push_swap.h"

int	stack_reverse_rotate(t_stack *stack)
{
	int	last;

	if (stack->len < 2)
		return (0);
	last = stack_at(stack, stack->len - 1);
	stack->start = (stack->start + stack->cap - 1) % stack->cap;
	*stack_at_mut(stack, 0) = last;
	return (1);
}

int	reverse_rotatea(t_context *ctx)
{
	int	ret;

	ret = stack_reverse_rotate(&ctx->a);
	if (ret)
		ft_printf("rra\n");
	ctx->bench.rra_ops += ret;
	return (ret);
}

int	reverse_rotateb(t_context *ctx)
{
	int	ret;

	ret = stack_reverse_rotate(&ctx->b);
	if (ret)
		ft_printf("rrb\n");
	ctx->bench.rrb_ops += ret;
	return (ret);
}

int	reverse_rotate_all(t_context *ctx)
{
	int	changed_a;
	int	changed_b;

	changed_a = stack_reverse_rotate(&ctx->a);
	changed_b = stack_reverse_rotate(&ctx->b);
	if (!changed_a && !changed_b)
		return (0);
	ft_printf("rrr\n");
	ctx->bench.rrr_ops++;
	return (1);
}
