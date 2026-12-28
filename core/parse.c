/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malquran <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 14:20:00 by malquran          #+#    #+#             */
/*   Updated: 2026/12/20 14:31:42 by malquran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	init_input(t_input *in)
{
	in->ranks = NULL;
	in->n = 0;
	in->strat = STRAT_NONE;
	in->bench = 0;
	in->mistakes = 0;
	in->pairs = 0;
}

static int	read_flag(char *arg, t_input *in)
{
	t_strat	strat;

	if (ft_strcmp(arg, "--bench") == 0)
	{
		in->bench = 1;
		return (1);
	}
	strat = STRAT_NONE;
	if (ft_strcmp(arg, "--simple") == 0)
		strat = STRAT_SIMPLE;
	else if (ft_strcmp(arg, "--medium") == 0)
		strat = STRAT_MEDIUM;
	else if (ft_strcmp(arg, "--complex") == 0)
		strat = STRAT_COMPLEX;
	else if (ft_strcmp(arg, "--adaptive") == 0)
		strat = STRAT_ADAPTIVE;
	if (strat == STRAT_NONE)
		return (0);
	if (in->strat != STRAT_NONE && in->strat != strat)
		return (0);
	in->strat = strat;
	return (1);
}

static int	collect(int argc, char **argv, t_input *in, int *vals)
{
	int	i;
	int	total;
	int	count;

	i = 1;
	total = 0;
	while (i < argc)
	{
		count = 0;
		if (argv[i][0] == '-' && argv[i][1] == '-')
		{
			if (vals == NULL && !read_flag(argv[i], in))
				return (-1);
		}
		else
			count = scan_numbers(argv[i], vals, total);
		if (count < 0)
			return (-1);
		total += count;
		i++;
	}
	return (total);
}

static int	to_ranks(int *vals, int n, int *ranks)
{
	int	i;
	int	j;
	int	rank;

	i = 0;
	while (i < n)
	{
		rank = 0;
		j = 0;
		while (j < n)
		{
			if (vals[j] < vals[i])
				rank++;
			if (j != i && vals[j] == vals[i])
				return (0);
			j++;
		}
		ranks[i] = rank;
		i++;
	}
	return (1);
}

int	parse_input(int argc, char **argv, t_input *in)
{
	int	*vals;
	int	ok;

	init_input(in);
	in->n = collect(argc, argv, in, NULL);
	if (in->n < 0)
		return (0);
	if (in->n == 0)
		return (1);
	vals = malloc(sizeof(int) * in->n);
	in->ranks = malloc(sizeof(int) * in->n);
	if (vals == NULL || in->ranks == NULL)
		ok = 0;
	else
	{
		collect(argc, argv, in, vals);
		ok = to_ranks(vals, in->n, in->ranks);
	}
	free(vals);
	if (!ok)
	{
		free(in->ranks);
		in->ranks = NULL;
	}
	return (ok);
}
