/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malquran <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 14:20:00 by malquran          #+#    #+#             */
/*   Updated: 2026/12/20 14:31:42 by malquran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <limits.h>

static int	read_sign(char **s)
{
	int	sign;

	sign = 1;
	if (**s == '+' || **s == '-')
	{
		if (**s == '-')
			sign = -1;
		(*s)++;
	}
	return (sign);
}

static int	read_int(char **s, int *out)
{
	long long	val;
	int			sign;
	int			digits;

	val = 0;
	digits = 0;
	sign = read_sign(s);
	while (**s >= '0' && **s <= '9')
	{
		val = val * 10 + (**s - '0');
		if (val * sign > INT_MAX || val * sign < INT_MIN)
			return (0);
		digits++;
		(*s)++;
	}
	if (digits == 0)
		return (0);
	if (**s != '\0' && !ft_isspace(**s))
		return (0);
	*out = (int)(val * sign);
	return (1);
}

int	scan_numbers(char *arg, int *dst, int pos)
{
	int	count;
	int	value;

	count = 0;
	while (*arg)
	{
		while (ft_isspace(*arg))
			arg++;
		if (*arg == '\0')
			break ;
		if (!read_int(&arg, &value))
			return (-1);
		if (dst != NULL)
			dst[pos + count] = value;
		count++;
	}
	if (count == 0)
		return (-1);
	return (count);
}

void	free_input(t_input *in)
{
	free(in->ranks);
	in->ranks = NULL;
	in->n = 0;
}
