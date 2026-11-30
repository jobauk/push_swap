/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   stack.h                                            :+:    :+:            */
/*                                                     +:+                    */
/*   By: jaukes <jaukes@student.codam.nl>             +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/10/28 17:44:30 by jaukes        #+#    #+#                 */
/*   Updated: 2026/11/30 16:12:19 by jaukes        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#ifndef STACK_H
# define STACK_H

# include <stddef.h>

typedef struct s_context	t_context;

typedef struct s_stack
{
	int			*data;
	size_t		start;
	size_t		len;
	size_t		cap;
}	t_stack;

// primitives
t_stack	stack_new(size_t init);
void	stack_free(t_stack *stack);
void	stack_append(t_stack *stack, int n);
int		stack_at(t_stack *stack, size_t idx);
int		*stack_at_mut(t_stack *stack, size_t idx);

// rotate
int		rotatea(t_context *ctx);
int		rotateb(t_context *ctx);
int		rotate_all(t_context *ctx);

// reverse rotate
int		reverse_rotatea(t_context *ctx);
int		reverse_rotateb(t_context *ctx);
int		reverse_rotate_all(t_context *ctx);

// push
int		pusha(t_context *ctx);
int		pushb(t_context *ctx);

// swap
int		swapa(t_context *ctx);
int		swapb(t_context *ctx);
int		swap_all(t_context *ctx);

#endif
