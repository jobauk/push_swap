/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   checker.c                                          :+:    :+:            */
/*                                                     +:+                    */
/*   By: jaukes <jaukes@student.codam.nl>             +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/12/04 21:24:03 by jaukes        #+#    #+#                 */
/*   Updated: 2026/12/04 23:31:49 by jaukes        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "push_swap.h"
#include "stack.h"
#include "get_next_line.h"
#include <unistd.h>

static int	do_op(t_context *ctx, const char *op)
{
	if (ft_strcmp(op, "sa\n") == 0)
		swapa(ctx);
	else if (ft_strcmp(op, "sb\n") == 0)
		swapb(ctx);
	else if (ft_strcmp(op, "ss\n") == 0)
		swap_all(ctx);
	else if (ft_strcmp(op, "pa\n") == 0)
		pusha(ctx);
	else if (ft_strcmp(op, "pb\n") == 0)
		pushb(ctx);
	else if (ft_strcmp(op, "ra\n") == 0)
		rotatea(ctx);
	else if (ft_strcmp(op, "rb\n") == 0)
		rotateb(ctx);
	else if (ft_strcmp(op, "rr\n") == 0)
		rotate_all(ctx);
	else if (ft_strcmp(op, "rra\n") == 0)
		reverse_rotatea(ctx);
	else if (ft_strcmp(op, "rrb\n") == 0)
		reverse_rotateb(ctx);
	else if (ft_strcmp(op, "rrr\n") == 0)
		reverse_rotate_all(ctx);
	else
		return (-1);
	return (0);
}

static int	error(t_context *ctx)
{
	ft_putstr_fd("Error\n", STDERR_FILENO);
	stack_free(&ctx->a);
	stack_free(&ctx->b);
	return (1);
}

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

static int	check(t_context *ctx)
{
	char	*line;
	int		op_result;

	while (1)
	{
		line = get_next_line(STDIN_FILENO);
		if (!line)
			break ;
		op_result = do_op(ctx, line);
		free(line);
		if (op_result == -1)
			return (-1);
	}
	if (compute_disorder(&ctx->a) > 0.0 || ctx->b.len > 0)
		ft_puts("KO\n");
	else
		ft_puts("OK\n");
	return (0);
}

int	main(int argc, char *argv[])
{
	t_context	ctx;

	if (argc < 2)
		return (0);
	ctx = (t_context){0};
	ctx.is_checker = 1;
	if (parse_stack(&ctx.a, &ctx.b, argv + 1, argc - 1) == -1
		|| check_double(&ctx.a) == -1)
		return (error(&ctx));
	if (check(&ctx) == -1)
		return (error(&ctx));
	stack_free(&ctx.a);
	stack_free(&ctx.b);
}
