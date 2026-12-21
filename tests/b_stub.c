/* Member B test stub: simplified log + emit until Member A's engine lands. */
#include "push_swap.h"

#define STUB_CAP 100000

void	log_init(t_log *log)
{
	log->ops = malloc(STUB_CAP);
	log->len = 0;
	log->cap = STUB_CAP;
	log->failed = (log->ops == NULL);
}

void	log_add(t_log *log, t_op op)
{
	if (log->failed || log->len >= log->cap)
	{
		log->failed = 1;
		return ;
	}
	log->ops[log->len++] = (unsigned char)op;
}

void	log_free(t_log *log)
{
	free(log->ops);
	log->ops = NULL;
	log->len = 0;
	log->cap = 0;
}

void	emit(t_ps *ps, t_op op)
{
	apply_op(&ps->a, &ps->b, op);
	log_add(&ps->log, op);
}
