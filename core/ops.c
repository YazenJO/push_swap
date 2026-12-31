/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   ops.c                                             :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: yabusher <yazenbilal2005@gmail.com>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/21 20:04:04 by yabusher         #+#    #+#              */
/*   Updated: 2026/12/31 17:19:43 by yabusher        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	swap_top(t_stack *s)
{
	int	i0;
	int	i1;
	int	tmp;

	if (s->size < 2)
		return ;
	i0 = s->top;
	i1 = (s->top + 1) % s->cap;
	tmp = s->v[i0];
	s->v[i0] = s->v[i1];
	s->v[i1] = tmp;
}

static void	push_from(t_stack *dst, t_stack *src)
{
	if (src->size == 0)
		return ;
	st_push(dst, st_pop(src));
}

static void	rotate(t_stack *s)
{
	int	value;

	if (s->size < 2)
		return ;
	value = st_pop(s);
	s->v[(s->top + s->size) % s->cap] = value;
	s->size++;
}

static void	rrotate(t_stack *s)
{
	int	value;

	if (s->size < 2)
		return ;
	value = st_at(s, s->size - 1);
	s->size--;
	st_push(s, value);
}

void	apply_op(t_stack *a, t_stack *b, t_op op)
{
	if (op == OP_SA || op == OP_SS)
		swap_top(a);
	if (op == OP_SB || op == OP_SS)
		swap_top(b);
	if (op == OP_PA)
		push_from(a, b);
	if (op == OP_PB)
		push_from(b, a);
	if (op == OP_RA || op == OP_RR)
		rotate(a);
	if (op == OP_RB || op == OP_RR)
		rotate(b);
	if (op == OP_RRA || op == OP_RRR)
		rrotate(a);
	if (op == OP_RRB || op == OP_RRR)
		rrotate(b);
}
