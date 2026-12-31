/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   push_swap.h                                       :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: yabusher <yazenbilal2005@gmail.com>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/21 20:04:04 by yabusher         #+#    #+#              */
/*   Updated: 2026/12/31 17:19:43 by yabusher        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>

typedef enum e_op
{
	OP_SA,
	OP_SB,
	OP_SS,
	OP_PA,
	OP_PB,
	OP_RA,
	OP_RB,
	OP_RR,
	OP_RRA,
	OP_RRB,
	OP_RRR,
	OP_COUNT
}	t_op;

typedef enum e_strat
{
	STRAT_NONE,
	STRAT_SIMPLE,
	STRAT_MEDIUM,
	STRAT_COMPLEX,
	STRAT_ADAPTIVE
}	t_strat;

typedef enum e_regime
{
	REGIME_LOW,
	REGIME_MEDIUM,
	REGIME_HIGH
}	t_regime;

/*
** Circular stack: index i of the stack is v[(top + i) % cap].
** Index 0 is the top of the stack.
*/
typedef struct s_stack
{
	int	*v;
	int	cap;
	int	top;
	int	size;
}	t_stack;

typedef struct s_log
{
	unsigned char	*ops;
	int				len;
	int				cap;
	int				failed;
}	t_log;

typedef struct s_ps
{
	t_stack	a;
	t_stack	b;
	t_log	log;
}	t_ps;

typedef struct s_input
{
	int		*ranks;
	int		n;
	t_strat	strat;
	int		bench;
	long	mistakes;
	long	pairs;
}	t_input;

/*
** ra / rb are signed rotation counts: > 0 rotate up, < 0 rotate down.
*/
typedef struct s_move
{
	int	ra;
	int	rb;
	int	cost;
}	t_move;

typedef void	(*t_sorter)(t_ps *ps);

/* ---------------- Member A ---------------- */

/* core/utils.c */
int			ft_strlen(const char *s);
int			ft_strcmp(const char *a, const char *b);
int			ft_isspace(char c);
void		put_str_fd(const char *s, int fd);
void		put_error(void);

/* core/parse.c, core/parse_utils.c */
int			scan_numbers(char *arg, int *dst, int pos);
int			parse_input(int argc, char **argv, t_input *in);
void		free_input(t_input *in);

/* engine/log.c */
void		log_init(t_log *log);
void		log_add(t_log *log, t_op op);
void		log_free(t_log *log);
void		emit(t_ps *ps, t_op op);

/* engine/output.c */
int			print_log(const t_log *log);

/* engine/disorder.c */
void		measure_disorder(t_input *in);
t_regime	get_regime(const t_input *in);

/* engine/optimize.c */
void		optimize_log(t_log *log);

/* engine/bench.c */
void		print_bench(const t_input *in, const t_log *log);

/* engine/solve.c */
int			solve(const t_input *in, t_log *out);

/* ---------------- Member B ---------------- */

/* core/stack.c */
int			st_at(const t_stack *s, int i);
void		st_push(t_stack *s, int value);
int			st_pop(t_stack *s);
int			stacks_load(t_ps *ps, const int *ranks, int n);
void		stacks_free(t_ps *ps);

/* core/stack_utils.c */
int			st_find(const t_stack *s, int value);
int			st_index_of_min(const t_stack *s);
int			st_is_sorted(const t_stack *s);

/* core/ops.c */
void		apply_op(t_stack *a, t_stack *b, t_op op);

/* core/op_names.c */
const char	*op_name(t_op op);

/* strategies/moves.c */
void		spin(t_ps *ps, int count, t_op up, t_op down);
int			rot_dist(const t_stack *s, int idx);
void		bring_to_top(t_ps *ps, int on_b, int idx);
void		apply_move(t_ps *ps, t_move mv);

/* strategies/sort_small.c */
void		sort_three(t_ps *ps);
void		sort_small(t_ps *ps);

/* strategies/sort_radix.c */
void		sort_radix(t_ps *ps);

/* strategies/sort_chunk.c */
void		sort_chunk(t_ps *ps);

/* strategies/lis.c */
int			*lis_keep(const t_stack *a, int *kept);

/* strategies/insert_plan.c */
int			insert_pos(const t_stack *a, int x, int imin);
t_move		plan_move(const t_ps *ps, int j, int imin);

/* strategies/sort_insertion.c */
void		sort_insertion(t_ps *ps);

#endif
