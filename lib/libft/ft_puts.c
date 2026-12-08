/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   ft_puts.c                                          :+:    :+:            */
/*                                                     +:+                    */
/*   By: jaukes <jaukes@student.codam.nl>             +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/29 00:20:43 by jaukes        #+#    #+#                 */
/*   Updated: 2026/11/29 16:14:01 by jaukes        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <unistd.h>

void	ft_puts(const char *s)
{
	write(STDOUT_FILENO, s, ft_strlen(s));
}
