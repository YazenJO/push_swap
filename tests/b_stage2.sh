#!/bin/sh
# Member B test runner for Tasks 2.B-4.B: builds the in-process bench and
# checks every sorter that exists.
# Usage: sh tests/b_stage2.sh [runs]   (from the repo root, default 50 runs)
cd "$(dirname "$0")/.." || exit 1
mkdir -p tests/.build
CC=${CC:-gcc}
RUNS=${1:-50}
SORTERS="small radix"
DEFS=""
if [ -f strategies/sort_chunk.c ]; then
	DEFS="$DEFS -DHAVE_CHUNK"; SORTERS="$SORTERS chunk"
fi
if [ -f strategies/sort_insertion.c ]; then
	DEFS="$DEFS -DHAVE_INSERTION"; SORTERS="$SORTERS insertion"
fi
# shellcheck disable=SC2086
$CC -Wall -Wextra -Werror -Iincludes $DEFS core/*.c strategies/*.c \
	tests/b_stub.c tests/b_bench.c -Wl,--wrap=malloc -Wl,--wrap=free \
	-o tests/.build/b_bench || exit 1
BIN=./tests/.build/b_bench
FAIL=0

run() {
	$BIN "$@" || FAIL=$((FAIL + 1))
}

echo "== every order of 2..6 numbers =="
for s in $SORTERS; do
	for n in 2 3 4 5 6; do run "$s" perms "$n"; done
done

echo "== random 100 / 500 =="
for s in $SORTERS; do
	run "$s" rand 100 "$RUNS"
	run "$s" rand 500 "$RUNS"
done

echo
if [ "$FAIL" -eq 0 ]; then echo "ALL PASSED"; else echo "FAILURES: $FAIL"; exit 1; fi
