/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   ft_itoa.c                                          :+:    :+:            */
/*                                                     +:+                    */
/*   By: jaukes <jaukes@student.codam.nl>             +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/09/29 14:41:24 by jaukes        #+#    #+#                 */
/*   Updated: 2026/12/06 21:31:52 by jaukes        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

static int	calc_size(int n)
{
	int	size;

	size = 2;
	if (n < 0)
		size++;
	while (n >= 10 || n <= -10)
	{
		n /= 10;
		size++;
	}
	return (size);
}

char	*ft_itoa(int n)
{
	int		is_neg;
	int		size;
	char	*buf;

	is_neg = n < 0;
	size = calc_size(n);
	buf = malloc((size_t)size * sizeof(char));
	if (!buf)
		return (buf);
	buf[--size] = '\0';
	while (size-- > is_neg)
	{
		buf[size] = (char)ft_abs(n % 10) + '0';
		n /= 10;
	}
	if (is_neg)
		buf[0] = '-';
	return (buf);
}

// #include <stdio.h>
//
// int main() {
// 	printf("<%s>\n", ft_itoa(INT_MIN));
// 	printf("<%s>\n", ft_itoa(0));
// 	printf("<%s>\n", ft_itoa(INT_MAX));
// }
