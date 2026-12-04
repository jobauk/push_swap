/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   rotate.c                                           :+:    :+:            */
/*                                                     +:+                    */
/*   By: kivan-ei <kivan-ei@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/10/29 15:25:49 by kivan-ei      #+#    #+#                 */
/*   Updated: 2026/12/04 22:57:24 by jaukes        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "stack.h"
#include "push_swap.h"

int	stack_rotate(t_stack *stack)
{
	if (stack->len < 2)
		return (0);
	*stack_at_mut(stack, stack->len) = stack_at(stack, 0);
	stack->start = (stack->start + 1) % stack->cap;
	return (1);
}

int	rotatea(t_context *ctx)
{
	int	ret;

	ret = stack_rotate(&ctx->a);
	if (!ctx->is_checker && ret)
		ft_puts("ra\n");
	ctx->bench.ra_ops += ret;
	return (ret);
}

int	rotateb(t_context *ctx)
{
	int	ret;

	ret = stack_rotate(&ctx->b);
	if (!ctx->is_checker && ret)
		ft_puts("rb\n");
	ctx->bench.rb_ops += ret;
	return (ret);
}

int	rotate_all(t_context *ctx)
{
	int	changed_a;
	int	changed_b;

	changed_a = stack_rotate(&ctx->a);
	changed_b = stack_rotate(&ctx->b);
	if (!changed_a && !changed_b)
		return (0);
	if (!ctx->is_checker)
		ft_puts("rr\n");
	ctx->bench.rr_ops++;
	return (1);
}
