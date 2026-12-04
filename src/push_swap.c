/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   push_swap.c                                        :+:    :+:            */
/*                                                     +:+                    */
/*   By: jaukes <jaukes@student.codam.nl>             +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/10/27 23:26:42 by jaukes        #+#    #+#                 */
/*   Updated: 2026/12/05 00:48:28 by jaukes        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "stack.h"
#include "sort.h"
#include <unistd.h>

static double	compute_disorder(t_stack *stack)
{
	size_t	i;
	size_t	j;
	double	mistakes;
	double	total;

	i = 0;
	mistakes = 0;
	total = 0;
	if (stack->len <= 1)
		return (0);
	while (i < stack->len)
	{
		j = i + 1;
		while (j < stack->len)
		{
			total++;
			if (stack_at(stack, i) > stack_at(stack, j))
				mistakes++;
			j++;
		}
		i++;
	}
	return (mistakes / total);
}

int	parse_args(t_context *ctx, char *argv[], int argc)
{
	int			nflags;
	t_opts		opts;

	opts = (t_opts){0};
	nflags = parse_flags(&opts, ++argv, --argc);
	if (nflags == -1
		|| parse_stack(&ctx->b, &ctx->a, argv + nflags, argc - nflags) == -1
		|| check_double(&ctx->b) == -1)
	{
		write(STDERR_FILENO, "Error\n", 6);
		stack_free(&ctx->a);
		stack_free(&ctx->b);
		return (-1);
	}
	set_rank(&ctx->b, &ctx->a);
	ctx->bench.input_strat = S_ADAPTIVE;
	if (opts.strat != S_NONE)
		ctx->bench.input_strat = opts.strat;
	ctx->is_bench = opts.is_bench;
	return (0);
}

int	main(int argc, char *argv[])
{
	t_context	ctx;

	if (argc < 2)
		return (0);
	ctx = (t_context){0};
	if (parse_args(&ctx, argv, argc) == -1)
		return (1);
	ctx.bench.disorder = compute_disorder(&ctx.a);
	if (argc > 1)
	{
		if (ctx.bench.input_strat == S_SIMPLE)
			sort_simple(&ctx);
		else if (ctx.bench.input_strat == S_MEDIUM)
			sort_medium(&ctx);
		else if (ctx.bench.input_strat == S_COMPLEX)
			sort_complex(&ctx);
		else if (ctx.bench.input_strat == S_ADAPTIVE)
			sort_adaptive(&ctx);
	}
	if (ctx.is_bench)
		print_bench_results(&ctx.bench);
	stack_free(&ctx.a);
	stack_free(&ctx.b);
}
