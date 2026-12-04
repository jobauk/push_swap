/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   push_swap.c                                        :+:    :+:            */
/*                                                     +:+                    */
/*   By: jaukes <jaukes@student.codam.nl>             +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/10/27 23:26:42 by jaukes        #+#    #+#                 */
/*   Updated: 2026/12/04 14:22:56 by jaukes        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "stack.h"
#include "sort.h"
#include <stdio.h>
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

void	print_stack(t_stack *stack)
{
	size_t	i;

	i = 0;
	fprintf(stderr, "[");
	while (i < stack->len)
	{
		fprintf(stderr, "%d", stack_at(stack, i));
		if (++i < stack->len)
			fprintf(stderr, ", ");
	}
	fprintf(stderr, "]\n");
}

int	parse_args(t_context *ctx, char *argv[], int argc)
{
	int			nflags;
	t_opts		opts;

	opts = (t_opts){0};
	nflags = parse_flags(&opts, ++argv, --argc);
	if (nflags == -1
		|| parse_stack(&ctx->a, &ctx->b, argv + nflags, argc - nflags) == -1
		|| check_double(&ctx->a) == -1)
	{
		write(STDERR_FILENO, "Error\n", 35);
		stack_free(&ctx->a);
		stack_free(&ctx->b);
		return (-1);
	}
	ctx->bench.input_strat = S_ADAPTIVE;
	if (opts.strat != S_NONE)
		ctx->bench.input_strat = opts.strat;
	ctx->is_bench = opts.is_bench;
	return (0);
}

int	main(int argc, char *argv[])
{
	t_context	ctx;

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
