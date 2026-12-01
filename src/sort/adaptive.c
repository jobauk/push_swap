/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   adaptive.c                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: kivan-ei <kivan-ei@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/26 13:54:35 by kivan-ei      #+#    #+#                 */
/*   Updated: 2026/12/01 13:53:16 by jaukes        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "sort.h"

void	sort_adaptive(t_context *ctx)
{
	if (ctx->bench.disorder < 0.2)
	{
		ctx->bench.real_strat = S_SIMPLE;
		sort_simple(ctx);
	}
	else if (ctx->bench.disorder >= 0.2 && ctx->bench.disorder < 0.5)
	{
		ctx->bench.real_strat = S_MEDIUM;
		sort_medium(ctx);
	}
	else
	{
		ctx->bench.real_strat = S_COMPLEX;
		sort_complex(ctx);
	}
}
