/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   push_swap.h                                        :+:    :+:            */
/*                                                     +:+                    */
/*   By: kivan-ei <kivan-ei@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/10/28 12:59:43 by kivan-ei      #+#    #+#                 */
/*   Updated: 2026/12/04 23:01:17 by jaukes        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "stack.h"

typedef enum e_strategy
{
	S_NONE,
	S_SIMPLE,
	S_MEDIUM,
	S_COMPLEX,
	S_ADAPTIVE,
}	t_strategy;

typedef struct s_bench
{
	double				disorder;
	t_strategy			input_strat;
	t_strategy			real_strat;
	unsigned long long	sa_ops;
	unsigned long long	sb_ops;
	unsigned long long	ss_ops;
	unsigned long long	pa_ops;
	unsigned long long	pb_ops;
	unsigned long long	ra_ops;
	unsigned long long	rb_ops;
	unsigned long long	rr_ops;
	unsigned long long	rra_ops;
	unsigned long long	rrb_ops;
	unsigned long long	rrr_ops;
}	t_bench;

typedef struct s_opts
{
	t_strategy	strat;
	int			is_bench;
}	t_opts;

typedef struct s_context
{
	t_stack	a;
	t_stack	b;
	t_bench	bench;
	int		is_bench;
	int		is_checker;
}	t_context;

int		ft_strtoi(const char *s, int *status);

void	print_stack(t_stack *stack);

void	print_bench_results(t_bench *bench);

int		check_double(t_stack *a);

int		parse_stack(t_stack *a, t_stack *b, char *argv[], int argc);

int		parse_flags(t_opts *opts, char *argv[], int argc);

void	set_rank(t_stack *a, t_stack *b);

#endif
