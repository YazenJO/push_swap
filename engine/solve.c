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

int	solve(t_input *in, t_log *out)
{
	t_ps	ps;

	log_init(&ps.log);
	if (!stacks_load(&ps.a, &ps.b, in->ranks, in->n))
		return (0);
	if (!st_is_sorted(&ps.a))
	{
		if (in->n <= 5)
			sort_small(&ps);
		else
			sort_radix(&ps);
	}
	free(ps.a.v);
	free(ps.b.v);
	if (ps.log.failed)
	{
		log_free(&ps.log);
		return (0);
	}
	*out = ps.log;
	return (1);
}
