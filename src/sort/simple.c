/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   simple.c                                           :+:    :+:            */
/*                                                     +:+                    */
/*   By: kivan-ei <kivan-ei@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/06 13:54:35 by kivan-ei      #+#    #+#                 */
/*   Updated: 2026/12/03 16:07:18 by kivan-ei      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "sort.h"
#include "stack.h"

void	sort_simple(t_context *ctx)
{
	size_t	i;
	size_t	j;

	ctx->bench.real_strat = S_SIMPLE;
	i = 0;
	if (!ctx->a.len || ctx->bench.disorder == 0.0)
		return ;
	while (i++ < ctx->a.len - 1)
	{
		j = 0;
		while (j++ < ctx->a.len - 1)
		{
			if (stack_at(&ctx->a, 0) > stack_at(&ctx->a, 1))
				swapa(ctx);
			rotatea(ctx);
		}
		rotatea(ctx);
	}
}
