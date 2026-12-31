/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   output.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malquran <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 14:20:00 by malquran          #+#    #+#             */
/*   Updated: 2026/12/20 14:31:42 by malquran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	copy_name(char *buf, int pos, const char *name)
{
	int	i;

	i = 0;
	while (name[i])
	{
		buf[pos] = name[i];
		pos++;
		i++;
	}
	buf[pos] = '\n';
	pos++;
	return (pos);
}

int	print_log(const t_log *log)
{
	char	*buf;
	int		i;
	int		pos;
	int		ok;

	if (log->len == 0)
		return (1);
	buf = malloc(log->len * 4);
	if (buf == NULL)
		return (0);
	i = 0;
	pos = 0;
	while (i < log->len)
	{
		pos = copy_name(buf, pos, op_name(log->ops[i]));
		i++;
	}
	ok = 1;
	if (write(1, buf, pos) < 0)
		ok = 0;
	free(buf);
	return (ok);
}
