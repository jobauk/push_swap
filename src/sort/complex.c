/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   complex.c                                          :+:    :+:            */
/*                                                     +:+                    */
/*   By: jaukes <jaukes@student.codam.nl>             +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/30 15:10:01 by jaukes        #+#    #+#                 */
/*   Updated: 2026/12/03 17:25:39 by jaukes        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "stack.h"
#include <stddef.h>

void	print_stack(t_stack *stack);

static int	choose_pivot(t_stack *stack, size_t n)
{
	size_t	i;
	int		low;
	int		mid;
	int		high;

	i = 0;
	low = stack_at(stack, 0);
	high = stack_at(stack, 0);
	while (i < n)
	{
		if (stack_at(stack, i) < low)
			low = stack_at(stack, i);
		if (stack_at(stack, i) > high)
			high = stack_at(stack, i);
		i++;
	}
	if (n <= 2)
		return (low);
	mid = low / 2 + high / 2 + (low % 2 + high % 2) / 2;
	i = 0;
	while (i < n)
	{
		if (stack_at(stack, i) <= mid && stack_at(stack, i) > low)
			low = stack_at(stack, i);
		if (stack_at(stack, i) > mid && stack_at(stack, i) < high)
			high = stack_at(stack, i);
		i++;
	}
	return (low);
}

static void	sort_a(t_context *ctx, size_t n);

static void	sort_b(t_context *ctx, size_t n)
{
	int		pivot;
	size_t	moved;
	size_t	kept;
	size_t	i;

	if (n < 2)
		return ;
	pivot = choose_pivot(&ctx->b, n);
	i = 0;
	moved = 0;
	while (i++ < n)
	{
		if (stack_at(&ctx->b, 0) > pivot)
			moved += (size_t)pusha(ctx);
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
	int		pivot;
	size_t	moved;
	size_t	kept;
	size_t	i;

	if (n < 2)
		return ;
	pivot = choose_pivot(&ctx->a, n);
	i = 0;
	moved = 0;
	while (i++ < n)
	{
		if (stack_at(&ctx->a, 0) <= pivot)
			moved += (size_t)pushb(ctx);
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
	if (ctx->bench.disorder == 0.0)
		return ;
	sort_a(ctx, ctx->a.len);
}
