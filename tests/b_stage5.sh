#!/bin/sh
# Member B stress runner for Task 5.B (all four sorters).
#   1. sizes 0-6, 100, 500: random runs, no KO, no leak
#   2. nearly sorted (10 neighbour swaps), reversed and already sorted input
#   3. sizes 0, 1, 2: nothing hangs or crashes
# Usage: sh tests/b_stage5.sh [runs]   (from the repo root, default 1000)
cd "$(dirname "$0")/.." || exit 1
mkdir -p tests/.build
CC=${CC:-gcc}
RUNS=${1:-1000}
SORTERS="small radix chunk insertion"
# shellcheck disable=SC2086
$CC -O2 -Wall -Wextra -Werror -Iincludes -DHAVE_CHUNK -DHAVE_INSERTION \
	core/*.c strategies/*.c tests/b_stub.c tests/b_bench.c \
	-Wl,--wrap=malloc -Wl,--wrap=free -o tests/.build/b_bench5 || exit 1
BIN=./tests/.build/b_bench5
FAIL=0

run() {
	$BIN "$@" || FAIL=$((FAIL + 1))
}

echo "== random, $RUNS runs per size =="
for s in $SORTERS; do
	for n in 0 1 2 3 4 5 6 100 500; do run "$s" rand "$n" "$RUNS"; done
done

echo "== nearly sorted (10 neighbour swaps) =="
for s in $SORTERS; do
	for n in 100 500; do run "$s" near "$n" 200; done
done

echo "== reversed and already sorted =="
for s in $SORTERS; do
	for n in 1 2 3 5 100 500; do
		run "$s" rev "$n"
		run "$s" sorted "$n"
	done
done

echo
if [ "$FAIL" -eq 0 ]; then echo "ALL PASSED"; else echo "FAILURES: $FAIL"; exit 1; fi
