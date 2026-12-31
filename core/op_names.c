/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   op_names.c                                        :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: yabusher <yazenbilal2005@gmail.com>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/21 20:04:04 by yabusher         #+#    #+#              */
/*   Updated: 2026/12/31 17:19:43 by yabusher        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

const char	*op_name(t_op op)
{
	static const char	*names[OP_COUNT] = {
		"sa", "sb", "ss", "pa", "pb", "ra",
		"rb", "rr", "rra", "rrb", "rrr"};

	if ((int)op < 0 || op >= OP_COUNT)
		return ("");
	return (names[op]);
}
