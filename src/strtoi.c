/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   strtoi.c                                           :+:    :+:            */
/*                                                     +:+                    */
/*   By: jaukes <jaukes@student.codam.nl>             +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/10/28 18:03:45 by jaukes        #+#    #+#                 */
/*   Updated: 2026/12/03 13:45:17 by jaukes        ########   odam.nl         */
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
		c = *s++ - '0';
		if (res >= INT_MIN / 10 + c && res <= INT_MAX / 10 - c)
			res = res * 10 + c * sign;
		else
			break ;
	}
	if (*s)
		*status = -1;
	return (res);
}
