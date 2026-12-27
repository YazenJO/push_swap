/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   sort_chunk.c                                      :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: yabusher <yazenbilal2005@gmail.com>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/28 20:30:00 by yabusher         #+#    #+#              */
/*   Updated: 2026/12/28 20:30:00 by yabusher        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	isqrt(int n)
{
	int	r;

	r = 0;
	while ((r + 1) * (r + 1) <= n)
		r++;
	return (r);
}

static void	push_chunk(t_ps *ps, int lo, int hi, int w)
{
	int	need;
	int	v;

	need = hi - lo;
	while (need > 0)
	{
		v = st_at(&ps->a, 0);
		if (v >= lo && v < hi)
		{
			emit(ps, OP_PB);
			need--;
			if (v < lo + w / 2 && ps->b.size > 1)
				emit(ps, OP_RB);
		}
		else
			emit(ps, OP_RA);
	}
}

static void	pull_pair(t_ps *ps, int vmax, int inext)
{
	bring_to_top(ps, 1, inext);
	emit(ps, OP_PA);
	bring_to_top(ps, 1, st_find(&ps->b, vmax));
	emit(ps, OP_PA);
	emit(ps, OP_SA);
}

static void	pull_max(t_ps *ps)
{
	int	vmax;
	int	imax;
	int	inext;

	vmax = ps->b.size - 1;
	imax = st_find(&ps->b, vmax);
	inext = -1;
	if (vmax >= 1)
		inext = st_find(&ps->b, vmax - 1);
	if (inext >= 0 && rot_dist(&ps->b, inext) < rot_dist(&ps->b, imax))
		pull_pair(ps, vmax, inext);
	else
	{
		bring_to_top(ps, 1, imax);
		emit(ps, OP_PA);
	}
}

void	sort_chunk(t_ps *ps)
{
	int	n;
	int	w;
	int	lo;
	int	hi;

	n = ps->a.size;
	if (st_is_sorted(&ps->a))
		return ;
	w = 3 * isqrt(n);
	if (w < 1)
		w = 1;
	lo = 0;
	while (lo < n)
	{
		hi = lo + w;
		if (hi > n)
			hi = n;
		push_chunk(ps, lo, hi, w);
		lo += w;
	}
	while (ps->b.size > 0)
		pull_max(ps);
}
