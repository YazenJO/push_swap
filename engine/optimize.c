/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   optimize.c                                        :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: yabusher <yazenbilal2005@gmail.com>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/31 16:30:00 by yabusher         #+#    #+#              */
/*   Updated: 2026/12/31 16:30:00 by yabusher        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_inverse(int x, int y)
{
	static const int	inverse[OP_COUNT] = {OP_SA, OP_SB, OP_SS, OP_PB,
		OP_PA, OP_RRA, OP_RRB, OP_RRR, OP_RA, OP_RB, OP_RR};

	return (inverse[x] == y);
}

static int	is_pair(int x, int y, int want_x, int want_y)
{
	return ((x == want_x && y == want_y) || (x == want_y && y == want_x));
}

/* Returns the single op that does the work of x and y, or OP_COUNT. */
static int	merge_ops(int x, int y)
{
	if (is_pair(x, y, OP_SA, OP_SB))
		return (OP_SS);
	if (is_pair(x, y, OP_RA, OP_RB))
		return (OP_RR);
	if (is_pair(x, y, OP_RRA, OP_RRB))
		return (OP_RRR);
	return (OP_COUNT);
}

/*
** ops[0..w) is a stack of kept ops and r reads the rest. Each new op
** cancels the last kept one, merges with it, or is kept. w goes back on
** a cancel, so "ra pb pa rra" disappears completely.
*/
void	optimize_log(t_log *log)
{
	int	r;
	int	w;
	int	op;

	r = 0;
	w = 0;
	while (r < log->len)
	{
		op = log->ops[r];
		if (w > 0 && is_inverse(log->ops[w - 1], op))
			w--;
		else if (w > 0 && merge_ops(log->ops[w - 1], op) != OP_COUNT)
			log->ops[w - 1] = merge_ops(log->ops[w - 1], op);
		else
		{
			log->ops[w] = op;
			w++;
		}
		r++;
	}
	log->len = w;
}
