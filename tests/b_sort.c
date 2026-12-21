/* Member B sorter driver.
** Usage: b_sort <small|radix|chunk|insertion> n1 n2 n3 ...
** Prints: "<ops> OK" or "<ops> KO". Stub-only rank conversion (O(n^2)).
** Build with -DHAVE_CHUNK / -DHAVE_INSERTION once those sorters exist.
*/
#include "push_swap.h"
#include <stdio.h>
#include <string.h>

static t_sorter	pick_sorter(const char *name)
{
	if (strcmp(name, "small") == 0)
		return (sort_small);
	if (strcmp(name, "radix") == 0)
		return (sort_radix);
#ifdef HAVE_CHUNK
	if (strcmp(name, "chunk") == 0)
		return (sort_chunk);
#endif
#ifdef HAVE_INSERTION
	if (strcmp(name, "insertion") == 0)
		return (sort_insertion);
#endif
	return (NULL);
}

static int	*to_ranks(char **argv, int n)
{
	int	*ranks;
	int	*vals;
	int	i;
	int	j;

	ranks = malloc(sizeof(int) * (n + 1));
	vals = malloc(sizeof(int) * (n + 1));
	if (!ranks || !vals)
		return (free(ranks), free(vals), NULL);
	i = -1;
	while (++i < n)
		vals[i] = atoi(argv[i]);
	i = -1;
	while (++i < n)
	{
		ranks[i] = 0;
		j = -1;
		while (++j < n)
			if (vals[j] < vals[i])
				ranks[i]++;
	}
	free(vals);
	return (ranks);
}

int	main(int argc, char **argv)
{
	t_ps		ps;
	t_sorter	sorter;
	int			*ranks;
	int			n;
	int			ok;

	n = argc - 2;
	sorter = NULL;
	if (argc >= 2)
		sorter = pick_sorter(argv[1]);
	if (!sorter)
		return (fprintf(stderr, "unknown or missing sorter\n"), 2);
	ranks = to_ranks(argv + 2, n);
	memset(&ps, 0, sizeof(ps));
	if (!ranks || !stacks_load(&ps, ranks, n))
		return (free(ranks), 2);
	log_init(&ps.log);
	sorter(&ps);
	ok = st_is_sorted(&ps.a) && ps.b.size == 0 && ps.a.size == n
		&& !ps.log.failed;
	printf("%d %s\n", ps.log.len, ok ? "OK" : "KO");
	log_free(&ps.log);
	stacks_free(&ps);
	free(ranks);
	return (0);
}
