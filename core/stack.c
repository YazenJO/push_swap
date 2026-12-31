/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   stack.c                                           :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: yabusher <yazenbilal2005@gmail.com>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/21 20:04:04 by yabusher         #+#    #+#              */
/*   Updated: 2026/12/31 17:19:43 by yabusher        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Index 0 of the stack is v[top]; index i is v[(top + i) % cap].
** Moving the top cursor is O(1), shifting the array would be O(n).
*/
int	st_at(const t_stack *s, int i)
{
	return (s->v[(s->top + i) % s->cap]);
}

void	st_push(t_stack *s, int value)
{
	s->top = (s->top - 1 + s->cap) % s->cap;
	s->v[s->top] = value;
	s->size++;
}

int	st_pop(t_stack *s)
{
	int	value;

	value = s->v[s->top];
	s->top = (s->top + 1) % s->cap;
	s->size--;
	return (value);
}

/*
** Both stacks get room for n values. Ranks are pushed from last to
** first so ranks[0] ends on top of a. Returns 0 on malloc failure.
*/
int	stacks_load(t_ps *ps, const int *ranks, int n)
{
	int	cap;

	cap = n;
	if (cap < 1)
		cap = 1;
	ps->a.v = malloc(sizeof(int) * cap);
	ps->b.v = malloc(sizeof(int) * cap);
	if (!ps->a.v || !ps->b.v)
	{
		stacks_free(ps);
		return (0);
	}
	ps->a.cap = cap;
	ps->b.cap = cap;
	ps->a.top = 0;
	ps->b.top = 0;
	ps->a.size = 0;
	ps->b.size = 0;
	while (n > 0)
		st_push(&ps->a, ranks[--n]);
	return (1);
}

void	stacks_free(t_ps *ps)
{
	free(ps->a.v);
	free(ps->b.v);
	ps->a.v = NULL;
	ps->b.v = NULL;
	ps->a.size = 0;
	ps->b.size = 0;
}
