/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   push.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: kivan-ei <kivan-ei@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/10/29 15:20:56 by kivan-ei      #+#    #+#                 */
/*   Updated: 2026/12/04 22:40:28 by jaukes        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "push_swap.h"
#include "stack.h"

static int	stack_push(t_stack *dest, t_stack *src)
{
	if (src->len == 0)
		return (0);
	dest->start = (dest->start + dest->cap - 1) % dest->cap;
	*stack_at_mut(dest, 0) = stack_at(src, 0);
	src->start = (src->start + 1) % src->cap;
	src->len--;
	dest->len++;
	return (1);
}

int	pusha(t_context *ctx)
{
	int	ret;

	ret = stack_push(&ctx->a, &ctx->b);
	if (!ctx->is_checker && ret)
		ft_puts("pa\n");
	ctx->bench.pa_ops += ret;
	return (ret);
}

int	pushb(t_context *ctx)
{
	int	ret;

	ret = stack_push(&ctx->b, &ctx->a);
	if (!ctx->is_checker && ret)
		ft_puts("pb\n");
	ctx->bench.pb_ops += ret;
	return (ret);
}
