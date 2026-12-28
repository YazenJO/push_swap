/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malquran <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 14:20:00 by malquran          #+#    #+#             */
/*   Updated: 2026/12/20 14:31:42 by malquran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	log_init(t_log *log)
{
	log->ops = NULL;
	log->len = 0;
	log->cap = 0;
	log->failed = 0;
}

static int	log_grow(t_log *log)
{
	unsigned char	*bigger;
	int				new_cap;
	int				i;

	new_cap = 1024;
	if (log->cap > 0)
		new_cap = log->cap * 2;
	bigger = malloc(new_cap);
	if (bigger == NULL)
		return (0);
	i = 0;
	while (i < log->len)
	{
		bigger[i] = log->ops[i];
		i++;
	}
	free(log->ops);
	log->ops = bigger;
	log->cap = new_cap;
	return (1);
}

void	log_add(t_log *log, t_op op)
{
	if (log->failed)
		return ;
	if (log->len == log->cap && !log_grow(log))
	{
		log->failed = 1;
		return ;
	}
	log->ops[log->len] = (unsigned char)op;
	log->len++;
}

void	log_free(t_log *log)
{
	free(log->ops);
	log_init(log);
}

void	emit(t_ps *ps, t_op op)
{
	apply_op(&ps->a, &ps->b, op);
	log_add(&ps->log, op);
}
