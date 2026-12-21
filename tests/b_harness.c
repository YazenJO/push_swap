/*
** Member B test harness for Task 1.B (circular stack + 11 operations).
** Not part of push_swap. Compares the circular stacks against an
** independent array simulator and counts malloc / free for leaks.
**
** Build + run: sh tests/b_test.sh
** Leak counting needs: -Wl,--wrap=malloc -Wl,--wrap=free (the script
** adds it). Without it, build with -DNO_WRAP.
*/
#include "push_swap.h"
#include <stdio.h>
#include <string.h>

/* ------------------------------------------------------------------ */
/* malloc / free counting                                              */
/* ------------------------------------------------------------------ */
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

/* ------------------------------------------------------------------ */
/* Independent reference: index 0 = top, shifting arrays              */
/* ------------------------------------------------------------------ */
typedef struct s_ref
{
	int	*v;
	int	n;
}	t_ref;

static void	ref_swap(t_ref *s)
{
	int	t;

	if (s->n < 2)
		return ;
	t = s->v[0];
	s->v[0] = s->v[1];
	s->v[1] = t;
}

static void	ref_push(t_ref *dst, t_ref *src)
{
	if (src->n == 0)
		return ;
	memmove(dst->v + 1, dst->v, sizeof(int) * dst->n);
	dst->v[0] = src->v[0];
	dst->n++;
	src->n--;
	memmove(src->v, src->v + 1, sizeof(int) * src->n);
}

static void	ref_rot(t_ref *s)
{
	int	t;

	if (s->n < 2)
		return ;
	t = s->v[0];
	memmove(s->v, s->v + 1, sizeof(int) * (s->n - 1));
	s->v[s->n - 1] = t;
}

static void	ref_rrot(t_ref *s)
{
	int	t;

	if (s->n < 2)
		return ;
	t = s->v[s->n - 1];
	memmove(s->v + 1, s->v, sizeof(int) * (s->n - 1));
	s->v[0] = t;
}

static void	ref_apply(t_ref *a, t_ref *b, int op)
{
	if (op == OP_SA || op == OP_SS)
		ref_swap(a);
	if (op == OP_SB || op == OP_SS)
		ref_swap(b);
	if (op == OP_PA)
		ref_push(a, b);
	if (op == OP_PB)
		ref_push(b, a);
	if (op == OP_RA || op == OP_RR)
		ref_rot(a);
	if (op == OP_RB || op == OP_RR)
		ref_rot(b);
	if (op == OP_RRA || op == OP_RRR)
		ref_rrot(a);
	if (op == OP_RRB || op == OP_RRR)
		ref_rrot(b);
}

/* ------------------------------------------------------------------ */
/* Helpers                                                              */
/* ------------------------------------------------------------------ */
static unsigned int	g_seed = 42u;
static int			g_fail = 0;

static unsigned int	rnd(void)
{
	g_seed ^= g_seed << 13;
	g_seed ^= g_seed >> 17;
	g_seed ^= g_seed << 5;
	return (g_seed);
}

static void	shuffle(int *r, int n)
{
	int	i;
	int	j;
	int	t;

	i = 0;
	while (i < n)
	{
		r[i] = i;
		i++;
	}
	i = n - 1;
	while (i > 0)
	{
		j = rnd() % (i + 1);
		t = r[i];
		r[i] = r[j];
		r[j] = t;
		i--;
	}
}

#define CHECK(cond, ...) do { if (!(cond)) { g_fail++; \
	printf("  FAIL: "); printf(__VA_ARGS__); printf("\n"); } } while (0)

/* ------------------------------------------------------------------ */
/* Tests                                                                */
/* ------------------------------------------------------------------ */
static void	print_stacks(const char *label, t_ps *ps)
{
	int	i;

	printf("  %-4s a:", label);
	i = 0;
	while (i < ps->a.size)
		printf(" %d", st_at(&ps->a, i++));
	printf("  | b:");
	i = 0;
	while (i < ps->b.size)
		printf(" %d", st_at(&ps->b, i++));
	printf("\n");
}

/* Step 8 of Task 1.B: load 3 2 1 and print both stacks after each op. */
static void	test_ops_demo(void)
{
	t_ps	ps;
	int		r[3];
	t_op	seq[] = {OP_SA, OP_PB, OP_RA, OP_RRA, OP_PB, OP_PB, OP_RB,
		OP_RRB, OP_SB, OP_SS, OP_RR, OP_RRR, OP_PA, OP_PA, OP_PA};
	int		i;

	printf("[1.B] demo: load 3 2 1, every op printed\n");
	r[0] = 3;
	r[1] = 2;
	r[2] = 1;
	memset(&ps, 0, sizeof(ps));
	stacks_load(&ps, r, 3);
	print_stacks("load", &ps);
	i = 0;
	while (i < (int)(sizeof(seq) / sizeof(seq[0])))
	{
		apply_op(&ps.a, &ps.b, seq[i]);
		print_stacks(op_name(seq[i]), &ps);
		i++;
	}
	stacks_free(&ps);
}

static int	same_as_ref(t_ps *ps, t_ref *ra, t_ref *rb)
{
	int	i;

	if (ps->a.size != ra->n || ps->b.size != rb->n)
		return (0);
	i = 0;
	while (i < ra->n)
	{
		if (st_at(&ps->a, i) != ra->v[i])
			return (0);
		i++;
	}
	i = 0;
	while (i < rb->n)
	{
		if (st_at(&ps->b, i) != rb->v[i])
			return (0);
		i++;
	}
	return (1);
}

/* Random op sequences: circular stacks must match the reference. */
static void	test_ops_fuzz(void)
{
	t_ps	ps;
	t_ref	ra;
	t_ref	rb;
	int		r[64];
	int		trial;
	int		step;
	int		n;
	int		op;

	printf("[1.B] fuzz: 2000 random op sequences vs reference\n");
	ra.v = malloc(sizeof(int) * 64);
	rb.v = malloc(sizeof(int) * 64);
	trial = 0;
	while (trial < 2000)
	{
		n = 1 + rnd() % 12;
		shuffle(r, n);
		memset(&ps, 0, sizeof(ps));
		stacks_load(&ps, r, n);
		memcpy(ra.v, r, sizeof(int) * n);
		ra.n = n;
		rb.n = 0;
		step = 0;
		while (step < 200)
		{
			op = rnd() % OP_COUNT;
			apply_op(&ps.a, &ps.b, op);
			ref_apply(&ra, &rb, op);
			if (!same_as_ref(&ps, &ra, &rb))
			{
				CHECK(0, "trial %d step %d op %s diverged", trial, step,
					op_name(op));
				break ;
			}
			step++;
		}
		stacks_free(&ps);
		trial++;
	}
	free(ra.v);
	free(rb.v);
}

static void	test_op_names(void)
{
	static const char	*want[OP_COUNT] = {"sa", "sb", "ss", "pa", "pb",
		"ra", "rb", "rr", "rra", "rrb", "rrr"};
	int					op;

	printf("[1.B] op_name\n");
	op = 0;
	while (op < OP_COUNT)
	{
		CHECK(strcmp(op_name(op), want[op]) == 0, "name of op %d", op);
		op++;
	}
	CHECK(op_name(OP_COUNT)[0] == '\0', "out of range (high)");
	CHECK(op_name(-1)[0] == '\0', "out of range (low)");
}

static void	test_utils(void)
{
	t_ps	ps;
	int		r[5] = {3, 0, 4, 1, 2};
	int		s[4] = {0, 1, 2, 3};

	printf("[1.B] st_find / st_index_of_min / st_is_sorted\n");
	memset(&ps, 0, sizeof(ps));
	stacks_load(&ps, r, 5);
	CHECK(st_at(&ps.a, 0) == 3, "ranks[0] not on top");
	CHECK(st_find(&ps.a, 4) == 2, "find 4");
	CHECK(st_find(&ps.a, 9) == -1, "find missing");
	CHECK(st_index_of_min(&ps.a) == 1, "min index");
	CHECK(!st_is_sorted(&ps.a), "unsorted seen as sorted");
	CHECK(st_index_of_min(&ps.b) == -1, "min of empty");
	CHECK(st_is_sorted(&ps.b), "empty not sorted");
	stacks_free(&ps);
	stacks_load(&ps, s, 4);
	CHECK(st_is_sorted(&ps.a), "sorted not seen");
	apply_op(&ps.a, &ps.b, OP_RA);
	CHECK(!st_is_sorted(&ps.a), "rotated seen as sorted");
	stacks_free(&ps);
}

int	main(void)
{
	long	baseline;

	baseline = g_live;
	(void)baseline;
	test_ops_demo();
	test_ops_fuzz();
	test_op_names();
	test_utils();
#ifndef NO_WRAP
	printf("\nlive allocations at exit: %ld (C runtime baseline %ld)\n",
		g_live, baseline);
	CHECK(g_live == baseline, "%ld allocation(s) leaked", g_live - baseline);
#endif
	printf("\n%s (%d failure(s))\n", g_fail ? "FAILED" : "ALL PASSED",
		g_fail);
	return (g_fail != 0);
}
