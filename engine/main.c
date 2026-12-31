/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malquran <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 14:20:00 by malquran          #+#    #+#             */
/*   Updated: 2026/12/20 14:31:42 by malquran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	run(t_input *in)
{
	t_log	log;
	int		ok;

	log_init(&log);
	measure_disorder(in);
	ok = solve(in, &log);
	if (ok)
		ok = print_log(&log);
	if (ok && in->bench)
		print_bench(in, &log);
	log_free(&log);
	return (ok);
}

int	main(int argc, char **argv)
{
	t_input	in;
	int		ok;

	if (!parse_input(argc, argv, &in))
	{
		put_error();
		return (1);
	}
	if (in.n == 0)
		return (0);
	if (in.strat == STRAT_NONE)
		in.strat = STRAT_ADAPTIVE;
	ok = run(&in);
	free_input(&in);
	if (!ok)
	{
		put_error();
		return (1);
	}
	return (0);
}
