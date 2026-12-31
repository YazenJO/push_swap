/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   moves.c                                           :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: yabusher <yazenbilal2005@gmail.com>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/28 20:30:00 by yabusher         #+#    #+#              */
/*   Updated: 2026/12/28 20:30:00 by yabusher        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	spin(t_ps *ps, int count, t_op up, t_op down)
{
	while (count > 0)
	{
		emit(ps, up);
		count--;
	}
	while (count < 0)
	{
		emit(ps, down);
		count++;
	}
}

int	rot_dist(const t_stack *s, int idx)
{
	if (idx <= s->size / 2)
		return (idx);
	return (s->size - idx);
}

void	bring_to_top(t_ps *ps, int on_b, int idx)
{
	t_stack	*s;
	int		count;

	s = &ps->a;
	if (on_b)
		s = &ps->b;
	count = idx;
	if (idx > s->size / 2)
		count = idx - s->size;
	if (on_b)
		spin(ps, count, OP_RB, OP_RRB);
	else
		spin(ps, count, OP_RA, OP_RRA);
}

void	apply_move(t_ps *ps, t_move mv)
{
	while (mv.ra > 0 && mv.rb > 0)
	{
		emit(ps, OP_RR);
		mv.ra--;
		mv.rb--;
	}
	while (mv.ra < 0 && mv.rb < 0)
	{
		emit(ps, OP_RRR);
		mv.ra++;
		mv.rb++;
	}
	spin(ps, mv.ra, OP_RA, OP_RRA);
	spin(ps, mv.rb, OP_RB, OP_RRB);
}
