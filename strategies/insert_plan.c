/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   insert_plan.c                                     :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: yabusher <yazenbilal2005@gmail.com>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/28 20:30:00 by yabusher         #+#    #+#              */
/*   Updated: 2026/12/28 20:30:00 by yabusher        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	max2(int a, int b)
{
	if (a > b)
		return (a);
	return (b);
}

static t_move	make_move(int ra, int rb, int cost)
{
	t_move	mv;

	mv.ra = ra;
	mv.rb = rb;
	mv.cost = cost;
	return (mv);
}

static void	keep_cheaper(t_move *best, t_move cur)
{
	if (cur.cost < best->cost)
		*best = cur;
}

int	insert_pos(const t_stack *a, int x, int imin)
{
	int	lo;
	int	hi;
	int	mid;

	lo = 0;
	hi = a->size;
	while (lo < hi)
	{
		mid = (lo + hi) / 2;
		if (st_at(a, (imin + mid) % a->size) > x)
			hi = mid;
		else
			lo = mid + 1;
	}
	if (lo == a->size)
		return (imin);
	return ((imin + lo) % a->size);
}

t_move	plan_move(const t_ps *ps, int j, int imin)
{
	t_move	best;
	int		ia;
	int		na;
	int		nb;

	na = ps->a.size;
	nb = ps->b.size;
	ia = insert_pos(&ps->a, st_at(&ps->b, j), imin);
	best = make_move(ia, j, max2(ia, j));
	keep_cheaper(&best, make_move(ia - na, j - nb, max2(na - ia, nb - j)));
	keep_cheaper(&best, make_move(ia, j - nb, ia + nb - j));
	keep_cheaper(&best, make_move(ia - na, j, na - ia + j));
	return (best);
}
