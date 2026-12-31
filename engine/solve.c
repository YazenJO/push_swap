/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   solve.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malquran <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 14:20:00 by malquran          #+#    #+#             */
/*   Updated: 2026/12/20 14:31:42 by malquran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Runs one sorter on its own copy of the stacks. Fails when memory ran
** out: the log says so, or the sorter stopped before a was sorted.
*/
static int	run_sorter(const t_input *in, t_sorter sort, t_log *out)
{
	t_ps	ps;
	int		ok;

	log_init(&ps.log);
	if (!stacks_load(&ps, in->ranks, in->n))
		return (0);
	sort(&ps);
	ok = !ps.log.failed && ps.b.size == 0 && st_is_sorted(&ps.a);
	stacks_free(&ps);
	if (!ok)
	{
		log_free(&ps.log);
		return (0);
	}
	optimize_log(&ps.log);
	*out = ps.log;
	return (1);
}

/*
** pool[0] is the guarantee and must work. The others only replace it
** when they are shorter.
*/
static int	race(const t_input *in, t_sorter *pool, int count, t_log *best)
{
	t_log	cur;
	int		i;

	if (!run_sorter(in, pool[0], best))
		return (0);
	i = 1;
	while (i < count)
	{
		if (run_sorter(in, pool[i], &cur))
		{
			if (cur.len < best->len)
			{
				log_free(best);
				*best = cur;
			}
			else
				log_free(&cur);
		}
		i++;
	}
	return (1);
}

static int	adaptive_pool(const t_input *in, t_sorter *pool)
{
	int	count;

	count = 0;
	if (get_regime(in) == REGIME_MEDIUM)
		pool[count++] = sort_chunk;
	else if (get_regime(in) == REGIME_HIGH)
		pool[count++] = sort_radix;
	pool[count++] = sort_insertion;
	if (in->n <= 5)
		pool[count++] = sort_small;
	return (count);
}

/* measure_disorder() must run first: 0 mistakes means already sorted. */
int	solve(const t_input *in, t_log *out)
{
	t_sorter	pool[3];
	int			count;

	if (in->mistakes == 0)
		return (1);
	count = 1;
	if (in->strat == STRAT_SIMPLE)
		pool[0] = sort_insertion;
	else if (in->strat == STRAT_MEDIUM)
		pool[0] = sort_chunk;
	else if (in->strat == STRAT_COMPLEX)
		pool[0] = sort_radix;
	else
		count = adaptive_pool(in, pool);
	return (race(in, pool, count, out));
}
