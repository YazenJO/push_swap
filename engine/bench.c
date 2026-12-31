/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   bench.c                                           :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: yabusher <yazenbilal2005@gmail.com>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/31 16:30:00 by yabusher         #+#    #+#              */
/*   Updated: 2026/12/31 16:30:00 by yabusher        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	put_nbr(long n)
{
	char	digit;

	if (n > 9)
		put_nbr(n / 10);
	digit = '0' + n % 10;
	if (write(2, &digit, 1) < 0)
		return ;
}

/* Percentage with 2 decimals, integers only (the rest is cut off). */
static void	print_disorder(const t_input *in)
{
	long	whole;
	long	decimals;

	whole = 0;
	decimals = 0;
	if (in->pairs > 0)
	{
		whole = in->mistakes * 100 / in->pairs;
		decimals = (in->mistakes * 100 % in->pairs) * 100 / in->pairs;
	}
	put_str_fd("[bench] disorder: ", 2);
	put_nbr(whole);
	put_str_fd(".", 2);
	if (decimals < 10)
		put_str_fd("0", 2);
	put_nbr(decimals);
	put_str_fd("%\n", 2);
}

static const char	*strategy_label(const t_input *in)
{
	if (in->strat == STRAT_SIMPLE)
		return ("Simple / O(n^2)");
	if (in->strat == STRAT_MEDIUM)
		return ("Medium / O(n*sqrt(n))");
	if (in->strat == STRAT_COMPLEX)
		return ("Complex / O(n*log(n))");
	if (get_regime(in) == REGIME_LOW)
		return ("Adaptive / O(n^2)");
	if (get_regime(in) == REGIME_MEDIUM)
		return ("Adaptive / O(n*sqrt(n))");
	return ("Adaptive / O(n*log(n))");
}

static void	print_count(const t_log *log, int op)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (i < log->len)
	{
		if (log->ops[i] == op)
			count++;
		i++;
	}
	put_str_fd(" ", 2);
	put_str_fd(op_name(op), 2);
	put_str_fd(": ", 2);
	put_nbr(count);
}

/* Everything goes to stderr, so stdout is the same without --bench. */
void	print_bench(const t_input *in, const t_log *log)
{
	int	op;

	print_disorder(in);
	put_str_fd("[bench] strategy: ", 2);
	put_str_fd(strategy_label(in), 2);
	put_str_fd("\n[bench] total_ops: ", 2);
	put_nbr(log->len);
	put_str_fd("\n[bench]", 2);
	op = 0;
	while (op < OP_COUNT)
	{
		print_count(log, op);
		op++;
	}
	put_str_fd("\n", 2);
}
