/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   sort_small.c                                      :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: yabusher <yazenbilal2005@gmail.com>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/15 14:25:12 by yabusher         #+#    #+#              */
/*   Updated: 2026/12/15 14:25:12 by yabusher        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	max_index(const t_stack *s)
{
	int	i;
	int	best;

	best = 0;
	i = 1;
	while (i < s->size)
	{
		if (st_at(s, i) > st_at(s, best))
			best = i;
		i++;
	}
	return (best);
}

void	sort_three(t_ps *ps)
{
	int	imax;

	imax = max_index(&ps->a);
	if (imax == 0)
		emit(ps, OP_RA);
	else if (imax == 1)
		emit(ps, OP_RRA);
	if (st_at(&ps->a, 0) > st_at(&ps->a, 1))
		emit(ps, OP_SA);
}

void	sort_small(t_ps *ps)
{
	if (ps->a.size <= 1 || st_is_sorted(&ps->a))
		return ;
	while (ps->a.size > 3)
	{
		bring_to_top(ps, 0, st_index_of_min(&ps->a));
		emit(ps, OP_PB);
	}
	if (ps->a.size == 2 && st_at(&ps->a, 0) > st_at(&ps->a, 1))
		emit(ps, OP_SA);
	else if (ps->a.size == 3)
		sort_three(ps);
	while (ps->b.size > 0)
		emit(ps, OP_PA);
}
