#!/bin/sh
# Member B test runner for Task 1.B: builds core/ stack + ops files with
# the harness and runs it.
# Usage: sh tests/b_test.sh            (from the repo root)
#        sh tests/b_test.sh valgrind   (also run under valgrind)
set -e
cd "$(dirname "$0")/.."
mkdir -p tests/.build
CC=${CC:-gcc}
SRC="core/stack.c core/stack_utils.c core/ops.c core/op_names.c"
$CC -Wall -Wextra -Werror -O2 -Iincludes $SRC tests/b_harness.c \
	-Wl,--wrap=malloc -Wl,--wrap=free -o tests/.build/b_harness
./tests/.build/b_harness
if [ "$1" = "valgrind" ]; then
	$CC -Wall -Wextra -Werror -g -DNO_WRAP -Iincludes $SRC \
		tests/b_harness.c -o tests/.build/b_harness_vg
	valgrind --leak-check=full --error-exitcode=1 \
		./tests/.build/b_harness_vg > /dev/null
fi
