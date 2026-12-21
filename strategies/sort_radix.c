/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   sort_radix.c                                      :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: yabusher <yazenbilal2005@gmail.com>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/15 15:05:24 by yabusher         #+#    #+#              */
/*   Updated: 2026/12/15 15:05:24 by yabusher        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	radix_pass(t_ps *ps, int bit, int n)
{
	while (n > 0)
	{
		if ((st_at(&ps->a, 0) >> bit) & 1)
			emit(ps, OP_RA);
		else
			emit(ps, OP_PB);
		n--;
	}
	while (ps->b.size > 0)
		emit(ps, OP_PA);
}

void	sort_radix(t_ps *ps)
{
	int	n;
	int	bit;

	n = ps->a.size;
	if (st_is_sorted(&ps->a))
		return ;
	bit = 0;
	while (((n - 1) >> bit) != 0)
	{
		radix_pass(ps, bit, n);
		bit++;
	}
}
