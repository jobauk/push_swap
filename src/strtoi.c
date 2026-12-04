/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   strtoi.c                                           :+:    :+:            */
/*                                                     +:+                    */
/*   By: jaukes <jaukes@student.codam.nl>             +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/10/28 18:03:45 by jaukes        #+#    #+#                 */
/*   Updated: 2026/12/04 00:00:58 by jaukes        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include <limits.h>

int	ft_strtoi(const char *s, int *status)
{
	int		res;
	int		sign;
	char	c;

	res = 0;
	sign = 1;
	*status = (*s < '0' || *s > '9') * -1;
	if (*s == '-')
		sign = -1;
	s += (*s == '-' || *s == '+');
	if (*s >= '0' && *s <= '9')
		*status = 0;
	while (*s >= '0' && *s <= '9')
	{
		c = *s - '0';
		if (res >= (INT_MIN + c) / 10 && res <= (INT_MAX - c) / 10)
			res = res * 10 + c * sign;
		else
			break ;
		s++;
	}
	if (*s)
		*status = -1;
	return (res);
}
