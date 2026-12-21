/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   main.c                                            :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: yabusher <yazenbilal2005@gmail.com>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/07 21:18:48 by yabusher         #+#    #+#              */
/*   Updated: 2026/12/12 22:08:40 by yabusher        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <string.h>
#include "push_swap.h"

static void	show(const char *title, t_ps *ps)
{
	int	i;

	printf("%-22s a: ", title);
	i = 0;
	while (i < ps->a.size)
		printf("%d ", st_at(&ps->a, i++));
	printf("\n");
}

static void	show_log(t_ps *ps)
{
	int	i;

	printf("ops emitted so far: ");
	i = 0;
	while (i < ps->log.len)
		printf("%s ", op_name((t_op) ps->log.ops[i++]));
	printf("\n\n");
}

static void	test_rot_dist(t_ps *ps)
{
	static const int	expected[10] = {0, 1, 2, 3, 4, 5, 4, 3, 2, 1};
	int					i;

	printf("--- rot_dist on a stack of %d ---\n", ps->a.size);
	i = 0;
	while (i < ps->a.size && i < 10)
	{
		printf("idx %d -> cost %d (expected %d) %s\n", i,
			rot_dist(&ps->a, i), expected[i],
			rot_dist(&ps->a, i) == expected[i] ? "OK" : "KO");
		i++;
	}
	printf("\n");
}

static void	test_spin(t_ps *ps)
{
	printf("--- spin ---\n");
	show("start", ps);
	spin(ps, 2, OP_RA, OP_RRA);
	show("spin +2  (ra ra)", ps);
	spin(ps, -1, OP_RA, OP_RRA);
	show("spin -1  (rra)", ps);
	spin(ps, 0, OP_RA, OP_RRA);
	show("spin  0  (nothing)", ps);
	spin(ps, -3, OP_RA, OP_RRA);
	show("spin -3  (rra x3)", ps);
	show_log(ps);
}

/* Reads the value at idx BEFORE the call, then checks it is on top after. */
static void	check_top(t_ps *ps, int on_b, int idx)
{
	t_stack	*s;
	int		want;

	s = &ps->a;
	if (on_b)
		s = &ps->b;
	want = st_at(s, idx);
	bring_to_top(ps, on_b, idx);
	printf("bring_to_top %c idx %d -> top %d (expected %d) %s\n",
		'a' + on_b, idx, st_at(s, 0), want,
		st_at(s, 0) == want ? "OK" : "KO");
}

static void	test_bring(t_ps *ps)
{
	printf("--- bring_to_top ---\n");
	spin(ps, 4, OP_PB, OP_PA);
	show("after 4 x pb", ps);
	printf("b has %d elements\n", ps->b.size);
	check_top(ps, 0, 3);
	check_top(ps, 0, 1);
	check_top(ps, 0, ps->a.size - 1);
	check_top(ps, 1, 2);
	check_top(ps, 1, 3);
	show_log(ps);
}

int	main(void)
{
	t_ps	ps;
	int		ranks[10];
	int		i;

	memset(&ps, 0, sizeof(ps));
	i = 0;
	while (i < 10)
	{
		ranks[i] = (i + 1) * 10;
		i++;
	}
	if (!stacks_load(&ps, ranks, 10))
		return (1);
	log_init(&ps.log);
	test_rot_dist(&ps);
	test_spin(&ps);
	test_bring(&ps);
	log_free(&ps.log);
	stacks_free(&ps);
	return (0);
}
