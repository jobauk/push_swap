/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   swap.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: kivan-ei <kivan-ei@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/10/29 15:24:12 by kivan-ei      #+#    #+#                 */
/*   Updated: 2026/12/03 15:30:19 by kivan-ei      ########   odam.nl         */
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
	if (stack_swap(&ctx->a) || stack_swap(&ctx->b))
	{
		ft_printf("ss\n");
		ctx->bench.ss_ops++;
		return (1);
	}
	return (0);
}
