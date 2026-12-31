/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   disorder.c                                        :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: yabusher <yazenbilal2005@gmail.com>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/31 16:30:00 by yabusher         #+#    #+#              */
/*   Updated: 2026/12/31 16:30:00 by yabusher        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Disorder = mistakes / pairs. A mistake is a pair where the bigger rank
** comes first (an inversion). Must run before solve().
*/
void	measure_disorder(t_input *in)
{
	int	i;
	int	j;

	in->mistakes = 0;
	in->pairs = 0;
	i = 0;
	while (i < in->n)
	{
		j = i + 1;
		while (j < in->n)
		{
			in->pairs++;
			if (in->ranks[i] > in->ranks[j])
				in->mistakes++;
			j++;
		}
		i++;
	}
}

/*
** Same tests as disorder < 0.2 and disorder < 0.5, but with integers, so
** the answer is exact on the limit. One number has no pairs: low.
*/
t_regime	get_regime(const t_input *in)
{
	if (in->pairs == 0 || in->mistakes * 5 < in->pairs)
		return (REGIME_LOW);
	if (in->mistakes * 2 < in->pairs)
		return (REGIME_MEDIUM);
	return (REGIME_HIGH);
}
