# **************************************************************************** #
#                                                                              #
#                                                        :::      ::::::::     #
#    Makefile                                          :+:      :+:    :+:     #
#                                                    +:+ +:+         +:+       #
#    By: yabusher <yazenbilal2005@gmail.com>       #+#  +:+       +#+          #
#                                                +#+#+#+#+#+   +#+             #
#    Created: 2026/12/31 16:30:00 by yabusher         #+#    #+#               #
#    Updated: 2026/12/31 16:30:00 by yabusher        ###   ########.fr         #
#                                                                              #
# **************************************************************************** #

NAME		= push_swap
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -MMD -MP
INCLUDES	= -Iincludes

CORE		= core/utils.c core/parse_utils.c core/parse.c \
			  core/stack.c core/stack_utils.c core/ops.c core/op_names.c
ENGINE		= engine/log.c engine/output.c engine/disorder.c \
			  engine/optimize.c engine/bench.c engine/solve.c engine/main.c
STRATEGIES	= strategies/moves.c strategies/sort_small.c \
			  strategies/sort_radix.c strategies/sort_chunk.c \
			  strategies/lis.c strategies/insert_plan.c \
			  strategies/sort_insertion.c

SRCS		= $(CORE) $(ENGINE) $(STRATEGIES)
OBJS		= $(SRCS:%.c=obj/%.o)
DEPS		= $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

obj/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -rf obj

fclean: clean
	rm -f $(NAME)

re: fclean
	$(MAKE) all

-include $(DEPS)

.PHONY: all clean fclean re
