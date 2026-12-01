/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   complex.c                                          :+:    :+:            */
/*                                                     +:+                    */
/*   By: jaukes <jaukes@student.codam.nl>             +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/30 15:10:01 by jaukes        #+#    #+#                 */
/*   Updated: 2026/12/01 15:29:14 by jaukes        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "stack.h"
#include <stddef.h>

void	print_stack(t_stack *stack);

static void	lowhigh(int *lo, int *hi, t_stack *stack, size_t n)
{
	size_t	i;

	i = 0;
	*lo = stack_at(stack, 0);
	*hi = stack_at(stack, 0);
	while (i < n)
	{
		if (stack_at(stack, i) < *lo)
			*lo = stack_at(stack, i);
		if (stack_at(stack, i) > *hi)
			*hi = stack_at(stack, i);
		i++;
	}
}

static void	sort_a(t_context *ctx, size_t n);

static void	sort_b(t_context *ctx, size_t n)
{
	int		low;
	int		high;
	long long	pivot;
	size_t	moved;
	size_t	kept;
	size_t	i;

	if (n < 2)
		return ;
	lowhigh(&low, &high, &ctx->b, n);
	if (low == high)
		return ;
	pivot = ((long long)low + (long long)high) / 2 - 1;
	i = 0;
	moved = 0;
	while (i++ < n)
	{
		if (stack_at(&ctx->b, 0) > pivot)
		{
			pusha(ctx);
			moved++;
		}
		else
			rotateb(ctx);
	}
	i = 0;
	kept = n - moved;
	while (i++ < kept)
		reverse_rotateb(ctx);
	sort_b(ctx, kept);
	sort_a(ctx, moved);
	while (moved--)
		pushb(ctx);
}

static void	sort_a(t_context *ctx, size_t n)
{
	int		low;
	int		high;
	long long		pivot;
	size_t	moved;
	size_t	kept;
	size_t	i;

	if (n < 2)
		return ;
	lowhigh(&low, &high, &ctx->a, n);
	if (low == high)
		return ;
	pivot = ((long long)low + (long long)high) / 2 - 1;
	i = 0;
	moved = 0;
	while (i++ < n)
	{
		if (stack_at(&ctx->a, 0) <= pivot)
		{
			pushb(ctx);
			moved++;
		}
		else
			rotatea(ctx);
	}
	i = 0;
	kept = n - moved;
	while (i++ < kept)
		reverse_rotatea(ctx);
	sort_a(ctx, kept);
	sort_b(ctx, moved);
	while (moved--)
		pusha(ctx);
}

void	sort_complex(t_context *ctx)
{
	ctx->bench.real_strat = S_COMPLEX;
	sort_a(ctx, ctx->a.len);
}
