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
