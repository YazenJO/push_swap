/* Member B in-process bench (one process = thousands of runs).
** Usage: b_bench <sorter> perms <n>        every order of n (n <= 8)
**        b_bench <sorter> rand <n> <runs>  random shuffles of 0..n-1
**        b_bench <sorter> near <n> <runs>  sorted + 10 neighbour swaps
**        b_bench <sorter> rev <n>          reversed (n-1..0)
**        b_bench <sorter> sorted <n>       already sorted
** Prints: "<sorter> <mode> n=.. runs=.. avg=.. max=.. ko=.. leaks=..".
** Exit code 1 when any run is KO or leaks memory.
** Leak counting needs -Wl,--wrap=malloc -Wl,--wrap=free (the script adds
** it). Without it, build with -DNO_WRAP and leaks always reads 0.
*/
#include "push_swap.h"
#include <stdio.h>
#include <string.h>

static long	g_live = 0;
#ifndef NO_WRAP
void	*__real_malloc(size_t size);
void	__real_free(void *p);

void	*__wrap_malloc(size_t size)
{
	void	*p;

	p = __real_malloc(size);
	if (p)
		g_live++;
	return (p);
}

void	__wrap_free(void *p)
{
	if (p)
		g_live--;
	__real_free(p);
}
#endif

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

static unsigned long long	next_rand(unsigned long long *seed)
{
	*seed = *seed * 6364136223846793005ULL + 1442695040888963407ULL;
	return (*seed >> 33);
}

/* Identity order, then 10 swaps of neighbours at random places. */
static void	nearly_sorted(int *p, int n, unsigned long long *seed)
{
	int	i;
	int	k;
	int	t;

	i = 0;
	while (i < n)
	{
		p[i] = i;
		i++;
	}
	k = 0;
	while (n > 1 && k < 10)
	{
		i = (int)(next_rand(seed) % (unsigned long long)(n - 1));
		t = p[i];
		p[i] = p[i + 1];
		p[i + 1] = t;
		k++;
	}
}

static void	reversed(int *p, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		p[i] = n - 1 - i;
		i++;
	}
}

int	main(int argc, char **argv)
{
	t_sorter			sorter;
	t_acc				acc;
	int					*p;
	int					n;
	long				runs;
	long				base;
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
	base = g_live;
	if (strcmp(argv[2], "perms") == 0)
	{
		do
			run_one(sorter, p, n, &acc);
		while (next_perm(p, n));
	}
	else if (strcmp(argv[2], "rev") == 0)
	{
		reversed(p, n);
		run_one(sorter, p, n, &acc);
	}
	else if (strcmp(argv[2], "sorted") == 0)
		run_one(sorter, p, n, &acc);
	else if (strcmp(argv[2], "near") == 0)
	{
		while (runs-- > 0)
		{
			nearly_sorted(p, n, &seed);
			run_one(sorter, p, n, &acc);
		}
	}
	else
	{
		while (runs-- > 0)
		{
			shuffle(p, n, &seed);
			run_one(sorter, p, n, &acc);
		}
	}
	base = g_live - base;
	printf("%s %s n=%d runs=%ld avg=%ld max=%d ko=%ld leaks=%ld\n", argv[1],
		argv[2], n, acc.runs, acc.total / acc.runs, acc.max, acc.ko, base);
	free(p);
	return (acc.ko != 0 || base != 0);
}
