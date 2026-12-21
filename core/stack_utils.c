#include "push_swap.h"

int	st_find(const t_stack *s, int value)
{
	int	i;

	i = 0;
	while (i < s->size)
	{
		if (st_at(s, i) == value)
			return (i);
		i++;
	}
	return (-1);
}

int	st_index_of_min(const t_stack *s)
{
	int	i;
	int	best;

	if (s->size == 0)
		return (-1);
	best = 0;
	i = 1;
	while (i < s->size)
	{
		if (st_at(s, i) < st_at(s, best))
			best = i;
		i++;
	}
	return (best);
}

int	st_is_sorted(const t_stack *s)
{
	int	i;

	i = 1;
	while (i < s->size)
	{
		if (st_at(s, i - 1) > st_at(s, i))
			return (0);
		i++;
	}
	return (1);
}
