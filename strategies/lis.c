/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   lis.c                                             :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: yabusher <yazenbilal2005@gmail.com>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/28 20:30:00 by yabusher         #+#    #+#              */
/*   Updated: 2026/12/28 20:30:00 by yabusher        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	lis_seq(const t_stack *a, int *seq)
{
	int	imin;
	int	k;

	imin = st_index_of_min(a);
	k = 0;
	while (k < a->size)
	{
		seq[k] = st_at(a, (imin + k) % a->size);
		k++;
	}
}

static void	lis_fill(const int *seq, int *len, int *prev, int n)
{
	int	k;
	int	p;

	k = 0;
	while (k < n)
	{
		len[k] = 1;
		prev[k] = -1;
		p = 0;
		while (p < k)
		{
			if (seq[p] < seq[k] && len[p] + 1 > len[k])
			{
				len[k] = len[p] + 1;
				prev[k] = p;
			}
			p++;
		}
		k++;
	}
}

static int	lis_best(const int *len, int n)
{
	int	k;
	int	best;

	if (n <= 0)
		return (-1);
	best = 0;
	k = 1;
	while (k < n)
	{
		if (len[k] > len[best])
			best = k;
		k++;
	}
	return (best);
}

static int	lis_mark(const int *seq, const int *prev, int k, int *keep)
{
	int	count;

	count = 0;
	while (k >= 0)
	{
		keep[seq[k]] = 1;
		count++;
		k = prev[k];
	}
	return (count);
}

int	*lis_keep(const t_stack *a, int *kept)
{
	int	*keep;
	int	*w;
	int	n;
	int	i;

	n = a->size;
	keep = malloc(sizeof(int) * (n + 1));
	w = malloc(sizeof(int) * 3 * (n + 1));
	if (!keep || !w)
	{
		free(keep);
		free(w);
		return (NULL);
	}
	i = 0;
	while (i <= n)
		keep[i++] = 0;
	lis_seq(a, w);
	lis_fill(w, w + n, w + 2 * n, n);
	*kept = lis_mark(w, w + 2 * n, lis_best(w + n, n), keep);
	free(w);
	return (keep);
}
