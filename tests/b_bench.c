/* Member B in-process bench (one process = thousands of runs).
** Usage: b_bench <sorter> perms <n>        every order of n (n <= 8)
**        b_bench <sorter> rand <n> <runs>  random shuffles of 0..n-1
** Prints: "<sorter> <mode> n=.. runs=.. avg=.. max=.. ko=..".
** Exit code 1 when any run is KO.
*/
#include "push_swap.h"
#include <stdio.h>
#include <string.h>

typedef struct s_acc
{
	long	runs;
	long	total;
	int		max;
	long	ko;
}	t_acc;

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

static void	run_one(t_sorter sorter, const int *ranks, int n, t_acc *acc)
{
	t_ps	ps;
	int		ok;

	memset(&ps, 0, sizeof(ps));
	if (!stacks_load(&ps, ranks, n))
		exit(2);
	log_init(&ps.log);
	sorter(&ps);
	ok = st_is_sorted(&ps.a) && ps.b.size == 0 && ps.a.size == n
		&& !ps.log.failed;
	acc->runs++;
	acc->total += ps.log.len;
	if (ps.log.len > acc->max)
		acc->max = ps.log.len;
	if (!ok)
		acc->ko++;
	log_free(&ps.log);
	stacks_free(&ps);
}

/* Next lexicographic permutation. Returns 0 after the last one. */
static int	next_perm(int *p, int n)
{
	int	i;
	int	j;
	int	t;

	i = n - 2;
	while (i >= 0 && p[i] > p[i + 1])
		i--;
	if (i < 0)
		return (0);
	j = n - 1;
	while (p[j] < p[i])
		j--;
	t = p[i];
	p[i] = p[j];
	p[j] = t;
	j = n - 1;
	i++;
	while (i < j)
	{
		t = p[i];
		p[i++] = p[j];
		p[j--] = t;
	}
	return (1);
}

static void	shuffle(int *p, int n, unsigned long long *seed)
{
	int	i;
	int	j;
	int	t;

	i = n;
	while (--i > 0)
	{
		*seed = *seed * 6364136223846793005ULL + 1442695040888963407ULL;
		j = (int)((*seed >> 33) % (unsigned long long)(i + 1));
		t = p[i];
		p[i] = p[j];
		p[j] = t;
	}
}

int	main(int argc, char **argv)
{
	t_sorter			sorter;
	t_acc				acc;
	int					*p;
	int					n;
	long				runs;
	unsigned long long	seed;

	sorter = NULL;
	if (argc >= 4)
		sorter = pick_sorter(argv[1]);
	if (!sorter)
		return (fprintf(stderr, "usage: see header\n"), 2);
	n = atoi(argv[3]);
	runs = 1;
	if (argc > 4)
		runs = atol(argv[4]);
	p = malloc(sizeof(int) * (n + 1));
	if (!p)
		return (2);
	memset(&acc, 0, sizeof(acc));
	seed = 42;
	for (int i = 0; i < n; i++)
		p[i] = i;
	if (strcmp(argv[2], "perms") == 0)
	{
		do
			run_one(sorter, p, n, &acc);
		while (next_perm(p, n));
	}
	else
	{
		while (runs-- > 0)
		{
			shuffle(p, n, &seed);
			run_one(sorter, p, n, &acc);
		}
	}
	printf("%s %s n=%d runs=%ld avg=%ld max=%d ko=%ld\n", argv[1], argv[2],
		n, acc.runs, acc.total / acc.runs, acc.max, acc.ko);
	free(p);
	return (acc.ko != 0);
}
