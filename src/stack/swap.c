/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   swap.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: kivan-ei <kivan-ei@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/10/29 15:24:12 by kivan-ei      #+#    #+#                 */
/*   Updated: 2026/12/04 00:09:04 by jaukes        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include "stack.h"
#include "push_swap.h"

static int	stack_swap(t_stack *stack)
{
	int	temp;

	if (stack->len < 2)
		return (0);
	temp = stack_at(stack, 0);
	*stack_at_mut(stack, 0) = stack_at(stack, 1);
	*stack_at_mut(stack, 1) = temp;
	return (1);
}

int	swapa(t_context *ctx)
{
	int	ret;

	ret = stack_swap(&ctx->a);
	if (ret)
		ft_printf("sa\n");
	ctx->bench.sa_ops += ret;
	return (ret);
}

int	swapb(t_context *ctx)
{
	int	ret;

	ret = stack_swap(&ctx->b);
	if (ret)
		ft_printf("sb\n");
	ctx->bench.sb_ops += ret;
	return (ret);
}

int	swap_all(t_context *ctx)
{
	int	changed_a;
	int	changed_b;

	changed_a = stack_swap(&ctx->a);
	changed_b = stack_swap(&ctx->b);
	if (!changed_a && !changed_b)
		return (0);
	ft_printf("ss\n");
	ctx->bench.ss_ops++;
	return (1);
}
