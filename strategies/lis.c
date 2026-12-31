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

/*
** longest[i] = how many numbers can stay in A if we start from seq[i].
** We go from the end, so every answer after i is already known.
*/
static void	fill_longest(const int *seq, int *longest, int n)
{
	int	i;
	int	j;

	i = n - 1;
	while (i >= 0)
	{
		longest[i] = 1;
		j = i + 1;
		while (j < n)
		{
			if (seq[j] > seq[i] && longest[j] + 1 > longest[i])
				longest[i] = longest[j] + 1;
			j++;
		}
		i--;
	}
}

/*
** Walk once from the smallest number and keep one number for each length:
** longest[0], then longest[0] - 1, ... down to 1.
*/
static void	mark_kept(const int *seq, const int *longest, int *keep, int n)
{
	int	i;
	int	need;
	int	last;

	need = longest[0];
	last = -1;
	i = 0;
	while (i < n)
	{
		keep[seq[i]] = (longest[i] == need && seq[i] > last);
		if (keep[seq[i]])
		{
			last = seq[i];
			need--;
		}
		i++;
	}
}

/*
** Returns keep[rank] = 1 if this rank stays in A, 0 if it goes to B.
** seq is stack A read from its smallest number, so the longest increasing
** sequence always starts at seq[0].
*/
int	*lis_keep(const t_stack *a, int *kept)
{
	int	*keep;
	int	*seq;
	int	*longest;
	int	min;
	int	i;

	keep = malloc(sizeof(int) * a->size);
	seq = malloc(sizeof(int) * a->size * 2);
	if (!keep || !seq)
		return (free(keep), free(seq), NULL);
	longest = seq + a->size;
	min = st_index_of_min(a);
	i = 0;
	while (i < a->size)
	{
		seq[i] = st_at(a, (min + i) % a->size);
		i++;
	}
	fill_longest(seq, longest, a->size);
	mark_kept(seq, longest, keep, a->size);
	*kept = longest[0];
	free(seq);
	return (keep);
}
