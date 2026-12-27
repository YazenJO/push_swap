/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   sort_insertion.c                                  :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: yabusher <yazenbilal2005@gmail.com>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/28 20:30:00 by yabusher         #+#    #+#              */
/*   Updated: 2026/12/28 20:30:00 by yabusher        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	nearest_loose(const t_stack *a, const int *keep)
{
	int	i;
	int	best;

	best = -1;
	i = 0;
	while (i < a->size)
	{
		if (!keep[st_at(a, i)]
			&& (best < 0 || rot_dist(a, i) < rot_dist(a, best)))
			best = i;
		i++;
	}
	return (best);
}

static void	push_loose(t_ps *ps, const int *keep, int loose, int half)
{
	int	idx;
	int	v;

	while (loose > 0)
	{
		idx = nearest_loose(&ps->a, keep);
		v = st_at(&ps->a, idx);
		bring_to_top(ps, 0, idx);
		emit(ps, OP_PB);
		if (v < half && ps->b.size > 1)
			emit(ps, OP_RB);
		loose--;
	}
}

static void	pick_next(const t_ps *ps, int imin, t_move *best)
{
	int		j;
	t_move	cur;

	best->cost = ps->a.size + ps->b.size + 1;
	j = 0;
	while (j < ps->b.size)
	{
		if (rot_dist(&ps->b, j) < best->cost)
		{
			cur = plan_move(ps, j, imin);
			if (cur.cost < best->cost)
				*best = cur;
		}
		j++;
	}
}

static void	insert_all(t_ps *ps)
{
	t_move	mv;

	while (ps->b.size > 0)
	{
		pick_next(ps, st_index_of_min(&ps->a), &mv);
		apply_move(ps, mv);
		emit(ps, OP_PA);
	}
}

void	sort_insertion(t_ps *ps)
{
	int	*keep;
	int	kept;

	if (st_is_sorted(&ps->a))
		return ;
	keep = lis_keep(&ps->a, &kept);
	if (!keep)
		return ;
	push_loose(ps, keep, ps->a.size - kept, ps->a.size / 2);
	free(keep);
	insert_all(ps);
	bring_to_top(ps, 0, st_index_of_min(&ps->a));
}
