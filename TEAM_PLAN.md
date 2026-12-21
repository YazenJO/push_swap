# push_swap — Team Build Plan

Shared doc: https://claude.ai/artifact/4LKeFurx86xvm4eevjoaKX

## How to use this plan

The work is split into 6 phases. **Member A** builds the input and the engine. **Member B** builds the stacks, the operations and every sorting strategy. Both work in parallel and only depend on each other at the hand-off points in the roadmap below.

Each task has 4 parts: **Goal** (what must work at the end), **Files**, **Steps** (how to do it, in order) and **Learn first** (sources to read before you start). Every task ends with a test, so you never build on broken code.

| Area | Owner | Files |
| --- | --- | --- |
| Helpers + parser | A | core/utils.c, core/parse.c, core/parse_utils.c |
| Log, output, main | A | engine/log.c, engine/output.c, engine/main.c |
| Disorder, peephole optimizer, bench | A | engine/disorder.c, engine/optimize.c, engine/bench.c |
| Adaptive solver (race) | A | engine/solve.c |
| Stack + 11 operations | B | core/stack.c, core/stack_utils.c, core/ops.c, core/op_names.c |
| Move helpers + small sort | B | strategies/moves.c, strategies/sort_small.c |
| Radix (complex) | B | strategies/sort_radix.c |
| Chunk (medium) | B | strategies/sort_chunk.c |
| LIS + insertion (simple) | B | strategies/lis.c, strategies/insert_plan.c, strategies/sort_insertion.c |
| Header, Makefile, README, tests | Both | includes/*.h, Makefile, README.md |

**Rule for the team:** the header `push_swap.h` is the contract. Change it only after you both agree, because both sides compile against it.

The reference for every line of the finished code is [WALKTHROUGH.md](WALKTHROUGH.md).

## Roadmap

```
            Member A: input, engine               Member B: stacks + strategies
          ┌──────────────────────────────────────────────────────────────────────┐
Phase 0   │ 0 · Setup together: sort by hand · header · Makefile · git branches  │
          └──────────────────┬─────────────────────────────────┬─────────────────┘
          ┌──────────────────▼──────────────┐   ┌──────────────▼──────────────────┐
Phase 1   │ 1.A Helpers + parser            │   │ 1.B Stack + 11 operations       │
          └──────────────────┬──────────────┘   └──────────────┬──────────────────┘
merge + test - - - - - - - - ┼ - - - - - - - - - - - - - - - - ┼ - - - - - - - - - -
          ┌──────────────────▼──────────────┐   ┌──────────────▼──────────────────┐
Phase 2   │ 2.A Log, emit, output, main     │   │ 2.B Moves, small sort, radix    │
          └──────────────────┬──────────────┘   └──────────────┬──────────────────┘
merge + test - - - - - - - - ┼ - - - - - - - - - - - - - - - - ┼ - - - - - - - - - -
          ┌──────────────────▼──────────────┐   ┌──────────────▼──────────────────┐
Phase 3   │ 3.A Test scripts                │   │ 3.B Chunk sort, O(n√n)          │
          └──────────────────┬──────────────┘   └──────────────┬──────────────────┘
merge + test - - - - - - - - ┼ - - - - - - - - - - - - - - - - ┼ - - - - - - - - - -
          ┌──────────────────▼──────────────┐   ┌──────────────▼──────────────────┐
Phase 4   │ 4.A Disorder, peephole, bench   │   │ 4.B LIS + greedy insertion      │
          └──────────────────┬──────────────┘   └──────────────┬──────────────────┘
merge + test - - - - - - - - ┼ - - - - - - - - - - - - - - - - ┼ - - - - - - - - - -
          ┌──────────────────▼──────────────┐   ┌──────────────▼──────────────────┐
Phase 5   │ 5.A solve(): race on copies     │   │ 5.B Tune + stress strategies    │
          └──────────────────┬──────────────┘   └──────────────┬──────────────────┘
merge + test - - - - - - - - ┼ - - - - - - - - - - - - - - - - ┼ - - - - - - - - - -
          ┌──────────────────▼─────────────────────────────────▼─────────────────┐
Finish    │ 5.C Together: norminette · no leaks · README · defense practice      │
          └──────────────────────────────────────────────────────────────────────┘
```

Two hand-offs matter most: A's main (2.A) needs B's radix from 2.B, and A's solve (5.A) needs all of B's sorters from Phase 4.

## Phase 0 — Setup (both, together)

At the end of this phase you both understand the rules, share one header, and have a Makefile that builds an empty program.

### Task 0.1 — Understand the problem (both)

**Goal:** each of you can sort 3 to 5 numbers by hand with the 11 instructions.

**Steps:**

1. Read the subject PDF twice. Underline every rule about errors and output.
2. Write the 11 instructions on paper: sa sb ss, pa pb, ra rb rr, rra rrb rrr. Next to each, draw what happens to a small stack.
3. Sort `2 1 3`, `3 2 1` and `5 4 3 2 1` by hand. Count your moves.
4. Play with a visualizer to see the moves happen.
5. Write the 4 error cases from the subject: not a number, out of int range, duplicate, bad flag.

**Learn first:** [push_swap visualizer](https://github.com/o-reo/push_swap_visualizer) · [Push_swap: the least amount of moves with two stacks (Medium)](https://medium.com/@jamierobertdawson/push-swap-the-least-amount-of-moves-with-two-stacks-d1e76a71789a) · [Stack data structure (Wikipedia)](https://en.wikipedia.org/wiki/Stack_(abstract_data_type))

### Task 0.2 — Write the header contract (both)

**Goal:** `includes/push_swap.h` compiles and holds every type and prototype.

**Steps:**

1. Add the include guard, `<stdlib.h>` and `<unistd.h>`.
2. Add `enum e_op` with the 11 instructions plus `OP_COUNT`. Numbers are cheaper to store and compare than strings.
3. Add `enum e_strat` (none, simple, medium, complex, adaptive) and `enum e_regime` (low, medium, high).
4. Add the structs: `t_stack` (v, cap, top, size), `t_log` (ops, len, cap, failed), `t_ps` (a, b, log), `t_input` (ranks, n, strat, bench, mistakes, pairs), `t_move` (ra, rb, cost).
5. Add `typedef void (*t_sorter)(t_ps *ps);` so every strategy has the same shape.
6. Write all prototypes, grouped by file. Each person then implements their own group.

**Learn first:** [Header files and include guards](https://en.wikipedia.org/wiki/Include_guard) · [Enums in C](https://en.cppreference.com/w/c/language/enum) · [Function pointers in C](https://www.geeksforgeeks.org/function-pointer-in-c/)

### Task 0.3 — Makefile + git (both)

**Goal:** `make`, `clean`, `fclean`, `re` work and running `make` twice does not relink.

**Steps:**

1. Set `CC = cc` and `CFLAGS = -Wall -Wextra -Werror -MMD -MP`. `-MMD -MP` makes .d files, so editing the header rebuilds the right objects.
2. List sources in groups: CORE, ENGINE, STRATEGIES.
3. Build objects into obj/ with a pattern rule that runs `mkdir -p $(dir $@)`.
4. Add `-include $(DEPS)` and `.PHONY`.
5. Create the git repo. Each member works on a branch (`a-parser`, `b-stack`…) and merges into main only when the task's test passes.
6. Add a stub main.c that returns 0 so the build works from day one.

**Learn first:** [GNU make manual](https://www.gnu.org/software/make/manual/make.html) · [Auto-dependency generation](https://make.mad-scientist.net/papers/advanced-auto-dependency-generation/) · [Git branching basics](https://git-scm.com/book/en/v2/Git-Branching-Basic-Branching-and-Merging) · [norminette](https://github.com/42School/norminette)

## Phase 1 — Foundations

At the end of this phase A can turn argv into ranks (or print Error), and B can run any of the 11 instructions on two stacks.

### Task 1.A — Helpers + parser (Member A)

**Goal:** `parse_input()` fills `t_input` with ranks 0…n-1 and the chosen flags, or returns 0 so main prints `Error`.

**Files:** core/utils.c, core/parse_utils.c, core/parse.c

**Steps:**

1. **Helpers (utils.c).** Write `ft_strlen`, `ft_strcmp`, `ft_isspace`, `put_str_fd`, and `put_error()` which writes `Error\n` to fd 2.
2. **Read one integer (`read_int` in parse_utils.c).**
    1. Accept one optional `+` or `-` and remember the sign.
    2. Read digits one by one: `val = val * 10 + digit`, in a `long`.
    3. After each digit, check `val * sign` against INT_MIN and INT_MAX. Stop at once if it is out of range, so the long never overflows.
    4. Fail if there were 0 digits (`"-"`, `"+"`) or if the next char is not a space or the end (`"1-2"`, `"12a"`).
3. **Read one argument (`scan_numbers`).** Skip spaces, call `read_int` for each token, so `"3 2 1"` gives 3 numbers. When `dst` is NULL, only count. An argument with no number (`""`, `"   "`) is an error.
4. **Read flags (`read_flag` in parse.c).** `--bench` sets bench = 1. `--simple`, `--medium`, `--complex`, `--adaptive` set the strategy. Two *different* strategy flags, or an unknown `--xxx`, is an error.
5. **Walk argv twice (`collect`).** First pass with vals = NULL only counts the numbers. Then malloc exactly that many ints and run the second pass to store them. This avoids guessing a size.
6. **Ranks + duplicates (`to_ranks`).** For each value, rank = how many values are smaller. If another index holds the same value, it is a duplicate: return 0. O(n²) is fine for 500 numbers. `0` and `-0` both become 0, so they count as duplicates.
7. **`parse_input`.** Init the struct, count, malloc, collect, rank, free the temporary vals array. On any error free everything and return 0. With 0 numbers return 1 and print nothing.
8. **Test** with a tiny main that prints the ranks:
    - `./push_swap 50 -3 8` → ranks `2 0 1`
    - `./push_swap "3 2" 1` → works
    - `one`, `1-2`, `+`, `""`, `2147483648`, `1 1`, `0 -0`, `--foo`, `--simple --complex` → `Error` on stderr
    - no arguments → prints nothing

**Learn first:** [strtol man page (overflow ideas)](https://man7.org/linux/man-pages/man3/strtol.3.html) · [Integer overflow (Wikipedia)](https://en.wikipedia.org/wiki/Integer_overflow) · [Ranking / coordinate compression](https://www.geeksforgeeks.org/coordinate-compression/) · [write(2) man page](https://man7.org/linux/man-pages/man2/write.2.html)

### Task 1.B — Circular stack + 11 operations (Member B)

**Goal:** `apply_op(a, b, op)` runs any instruction in O(1), and `op_name` converts `OP_RA` to `"ra"`.

**Files:** core/stack.c, core/stack_utils.c, core/ops.c, core/op_names.c

**Steps:**

1. **Pick the layout.** Each stack is an int array of size n (`cap`) with a `top` cursor and a `size`. Index 0 of the stack = `v[top]`, index i = `v[(top + i) % cap]`. Moving the cursor is O(1); shifting the array would be O(n) per move.
2. **`st_at`, `st_push`, `st_pop`.** Push moves `top` back by one (wrapping) and writes. Pop reads `v[top]` and moves `top` forward.
3. **`stacks_load`.** Malloc both arrays with cap n. Push ranks from last to first so ranks[0] ends on top. Free both on failure.
4. **4 primitives (ops.c):** `swap_top`, `push_from(dst, src)`, `rotate` (pop the top, write it just after the bottom), `rrotate` (read the bottom, shrink, push it on top). Each does nothing when the stack is too small.
5. **`apply_op`:** a switch on the 11 ops. `ss` = sa + sb, `rr` = ra + rb, `rrr` = rra + rrb.
6. **op_names.c:** a const array of the 11 names indexed by `t_op`. `op_name(op)` returns the name, or `""` if out of range. The output code needs it.
7. **stack_utils.c:** `st_find` (index of a value), `st_index_of_min`, `st_is_sorted` (each element smaller than the next).
8. **Test** with a main that loads `3 2 1`, applies `sa`, `pb`, `ra`, `rra` and prints both stacks after each. Check by hand that every op matches the subject, including on an empty b.

**Learn first:** [Circular buffer (Wikipedia)](https://en.wikipedia.org/wiki/Circular_buffer) · [Modulo arithmetic for wrap-around](https://en.wikipedia.org/wiki/Modular_arithmetic) · [switch statement in C](https://en.cppreference.com/w/c/language/switch)

**Hand-off:** when 1.A and 1.B both pass, merge to main. A now has stacks to load ranks into; B now has real input to sort.

## Phase 2 — First working push_swap

At the end of this phase `./push_swap` prints a valid (not yet short) solution for any input, using radix sort or the small sort.

### Task 2.A — Log, emit, output, main (Member A)

**Goal:** strategies never print. They call `emit()`, which runs the op and records it. main prints the whole log once at the end.

**Files:** engine/log.c, engine/output.c, engine/main.c, a temporary engine/solve.c

**Steps:**

1. **The log is a growing array (log.c).** `log_init` sets everything to 0. `log_grow` starts at 1024 bytes and doubles, copying the old bytes. One op fits in an `unsigned char`.
2. **`log_add`.** If the array is full, grow it. If malloc fails, set `failed = 1` and ignore later adds. Main checks `failed` and prints `Error`, so you never crash mid-sort.
3. **`emit(ps, op)`.** Call `apply_op(&ps->a, &ps->b, op)` then `log_add(&ps->log, op)`. This is the only function strategies use to move.
4. **`print_log` (output.c).** Build one buffer with every op name plus `\n`, then one `write(1, …)`. Thousands of small writes are slow.
5. **`main`.** Parse → on error `put_error()`. With 0 numbers return 0. Default the strategy to adaptive. Call `solve`, print the log, free everything.
6. **Temporary `solve`.** Until Phase 5, load the stacks with `stacks_load`, call one sorter (radix when B merges it; sort_small when n ≤ 5), and hand back the log. Free the stacks.
7. **Test:** `./push_swap 2 1 3` prints ops. Pipe the output into the visualizer or into `checker_linux` from the intra.

**Learn first:** [Dynamic array growth (Wikipedia)](https://en.wikipedia.org/wiki/Dynamic_array) · [Buffered vs unbuffered I/O](https://www.gnu.org/software/libc/manual/html_node/Stream-Buffering.html) · [malloc/free (cppreference)](https://en.cppreference.com/w/c/memory/malloc)

### Task 2.B — Move helpers, small sort, radix (Member B)

**Goal:** sort_small solves n ≤ 5 in at most 10 ops (the subject allows 12); sort_radix solves any n in at most 2n·⌈log₂ n⌉ ops.

**Files:** strategies/moves.c, strategies/sort_small.c, strategies/sort_radix.c

**Steps:**

1. **`spin(ps, count, up, down)`.** count > 0 → `up` that many times; count < 0 → `down`. One helper for ra/rra and rb/rrb.
2. **`rot_dist(s, idx)`.** If idx ≤ size/2 the cost is idx (rotate up), else size − idx (rotate down).
3. **`bring_to_top(ps, on_b, idx)`.** Turn idx into a signed count (idx or idx − size) and call `spin`.
4. **`apply_move(ps, mv)`.** While both ra and rb counts are positive, `rr`; while both are negative, `rrr`; then spin what is left. Sharing saves one op per pair.
5. **`sort_three`.** If the biggest is on top → `ra`; if it is in the middle → `rra`. Then if top > second → `sa`. At most 2 ops.
6. **`sort_small`.** While a has more than 3, bring the minimum to the top and `pb`. Sort three. `pa` everything back.
7. **`sort_radix`.** Work on ranks, so all numbers are 0…n-1 and non-negative. For bit = 0, 1, 2… while `(n-1) >> bit` is not 0: look at each of the n elements once — bit is 1 → `ra`, bit is 0 → `pb`. Then `pa` until b is empty. Stop early if a is already sorted.
8. **Test:** all 120 orders of 5 numbers must sort in ≤ 10 ops. Random 100 and 500 must give `OK` from `checker_linux`. Radix gives about 1005 ops for 100 numbers and about 6730 for 500: valid but too long for full marks. Phases 3 and 4 fix that.

**Learn first:** [Radix sort (Wikipedia)](https://en.wikipedia.org/wiki/Radix_sort) · [Bitwise operations in C](https://en.wikipedia.org/wiki/Bitwise_operations_in_C) · [Push swap tutorial (Medium, Ali Ogun)](https://medium.com/@ayogun/push-swap-c1f5d2d41e97)

**Hand-off:** merge B's sorters into main. From now on A can test the full program end to end.

## Phase 3 — Test scripts + medium strategy

At the end of this phase you have a test script, and `--medium` brings 100 numbers down to about 570 ops.

### Task 3.A — Test scripts (Member A)

**Goal:** `./push_swap $ARG | ./checker_linux $ARG` prints `OK` or `KO`, and one script tests hundreds of random inputs. `checker_linux` is the checker given by the intra.

**Files:** a tests/ script

**Steps:**

1. **Write tests/run.sh.** For sizes 3, 5, 100, 500: generate 50 random inputs with `shuf -i 0-9999 -n N`, run push_swap, pipe to `checker_linux`, and print OK count, max ops and average ops. Run it after every merge.
2. **Edge-case script:** loop over the Phase 1 error inputs and assert `Error` on stderr and nothing on stdout.

**Learn first:** [Pipes and stdin in the shell](https://www.gnu.org/software/bash/manual/html_node/Pipelines.html) · [shuf command](https://man7.org/linux/man-pages/man1/shuf.1.html) · [Push-Swap-Tester (community)](https://github.com/gemartin99/Push-Swap-Tester)

### Task 3.B — Chunk sort, O(n√n) (Member B)

**Goal:** `sort_chunk` sorts 100 numbers in about 570 ops and 500 in about 5000.

**Files:** strategies/sort_chunk.c

**Steps:**

1. **Chunk width.** w = 3 × ⌊√n⌋, computed with an integer loop (no math library). For 100: w = 30. The 3 was found by testing 1, 2, 3, 4 and keeping the best.
2. **Push one chunk (`push_chunk(lo, hi)`).** Look at the top of a. If its rank is in [lo, hi): `pb`. If it is also in the lower half of the chunk, `rb` so it goes to the bottom of b. Otherwise `ra`. Stop when every member of the chunk is in b.
3. **Repeat** for lo = 0, w, 2w… until a is empty. b now looks like a "mountain": big values near the top and bottom, small ones in the middle.
4. **Pull back (`pull_max`).** b holds 0…size-1, so the max is size−1. Find it and max−1. If max−1 is closer, bring it up and `pa`, then bring the max and `pa`, then `sa`. Otherwise bring the max and `pa`.
5. **Test:** random 100 and 500 with `checker_linux`; print op counts. Try w = 2√n and 4√n to see why 3 wins.

**Why it is O(n√n):** pushing costs at most n rotations per chunk, with n/w chunks, so n²/w. Pulling costs about w rotations per element, so n·w. Both are n√n when w ~ √n.

**Learn first:** [Chunk sort explained (Medium, Jamie Dawson)](https://medium.com/@jamierobertdawson/push-swap-the-least-amount-of-moves-with-two-stacks-d1e76a71789a) · [Big-O cheat sheet](https://www.bigocheatsheet.com/) · [Integer square root](https://en.wikipedia.org/wiki/Integer_square_root)

## Phase 4 — Measuring, cleaning, and the smart strategy

At the end of this phase the program knows how messy the input is, removes wasted moves, reports with `--bench`, and `--simple` (LIS + greedy insertion) is the shortest strategy on most inputs.

### Task 4.A — Disorder, peephole optimizer, bench (Member A)

**Goal:** `measure_disorder` and `get_regime` classify the input; `optimize_log` makes any log shorter or equal; `--bench` prints stats on stderr.

**Files:** engine/disorder.c, engine/optimize.c, engine/bench.c

**Steps:**

1. **Count mistakes (disorder.c).** For every pair i < j: pairs++, and if ranks[i] > ranks[j] then mistakes++. These are the "inversions". disorder = mistakes / pairs.
2. **Regime without floats.** disorder < 0.2 is tested as `mistakes * 5 < pairs`; disorder < 0.5 as `mistakes * 2 < pairs`. Integers give exact answers right on the threshold. Use `long`: 500 numbers give 124 750 pairs.
3. **Peephole: inverse table (optimize.c).** For each op store its inverse: sa↔sa, pa↔pb, ra↔rra, rb↔rrb, rr↔rrr, ss↔ss.
4. **Peephole: merge rule.** ra+rb → rr, rra+rrb → rrr, sa+sb → ss (either order).
5. **One pass with a read index r and a write index w.** Treat ops[0..w) as a stack of kept ops. If the last kept op is the inverse of ops[r], pop it (w--). Else if they merge, replace the last kept op. Else keep ops[r]. Because w goes back, `ra pb pa rra` cancels fully.
6. **Prove it to yourself:** each rule removes ops or replaces two with one, so the log never gets longer. Run `checker_linux` on optimized output to confirm it is still correct.
7. **Bench (bench.c).** On stderr print: disorder as a percentage with 2 decimals (integer maths), strategy name + complexity class, total ops, and a count per op. stdout must stay identical with or without `--bench`.
8. **Test:** `./push_swap --bench 3 2 1 2>&1 >/dev/null` shows only the bench; compare op counts before and after `optimize_log` on 500 numbers.

**Learn first:** [Inversions (Wikipedia)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)) · [Peephole optimization (Wikipedia)](https://en.wikipedia.org/wiki/Peephole_optimization) · [Two-pointer / in-place filtering technique](https://www.geeksforgeeks.org/two-pointers-technique/) · [stdout vs stderr redirection](https://www.gnu.org/software/bash/manual/html_node/Redirections.html)

### Task 4.B — LIS + greedy insertion sort (Member B)

**Goal:** `sort_insertion` keeps the longest already-sorted run in a, pushes the rest to b, and inserts each back at the cheapest cost. Target: under 700 ops for 100 and under 5500 for 500.

**Files:** strategies/lis.c, strategies/insert_plan.c, strategies/sort_insertion.c

**Steps:**

1. **Read a as a circle (lis.c).** Start at the minimum and read size elements with wrap-around. The sorted result is a circle too, so this finds more elements that can stay.
2. **LIS with dynamic programming.** len[k] = 1 and prev[k] = -1. For every p < k with seq[p] < seq[k] and len[p] + 1 ≥ len[k]: len[k] = len[p] + 1, prev[k] = p. O(n²) is fine.
3. **Mark the kept values.** Find the k with the biggest len, follow prev back, set keep[value] = 1. Return the keep array and how many were kept.
4. **Push the others (sort_insertion.c).** Bring the nearest non-kept element of a to the top (search from both ends). If the top is x and the next two y, z are kept with y < x < z, one `sa` fixes it and x becomes kept. Otherwise `pb`, and `rb` if x is in the lower half of the ranks.
5. **Find where x belongs in a (insert_plan.c).** a is always a rotated sorted circle, so binary-search from the minimum for the smallest value bigger than x. That position must come to the top before `pa`.
6. **Cheapest way to line up both stacks.** With ia = rotations in a and ib = rotations in b, try 4 options: both up (max(ia, ib) with rr), both down (rrr), a up + b down, a down + b up. Keep the cheapest as a `t_move`.
7. **Greedy loop.** For every element of b compute its cost; skip j when rot_dist(b, j) alone is already worse than the best. Run the best with `apply_move`, then `pa`. Repeat until b is empty.
8. **Finish:** bring the minimum of a to the top.
9. **Test:** `checker_linux` OK on 500 random inputs of 100 and 500; record average and max ops in the test script.

**Learn first:** [Longest increasing subsequence (cp-algorithms)](https://cp-algorithms.com/sequences/longest_increasing_subsequence.html) · [LIS (Wikipedia)](https://en.wikipedia.org/wiki/Longest_increasing_subsequence) · [Binary search (Wikipedia)](https://en.wikipedia.org/wiki/Binary_search_algorithm) · [Search in a rotated sorted array (LeetCode 33)](https://leetcode.com/problems/search-in-rotated-sorted-array/) · [Greedy algorithms (Wikipedia)](https://en.wikipedia.org/wiki/Greedy_algorithm)

## Phase 5 — Adaptive solver, polish, defense

At the end of this phase the default mode averages about 538 ops on 100 numbers and 4446 on 500, below the 700 / 5500 "excellent" targets, and both of you can explain every file.

### Task 5.A — solve(): run on copies and race (Member A)

**Goal:** `solve()` runs the forced strategy, or in adaptive mode races a guarantee method against insertion and keeps the shorter output.

**Files:** engine/solve.c (replaces the Phase 2 temporary one)

**Steps:**

1. **`run_sorter(in, sort, out)`.** Make a fresh `t_ps`, `log_init`, `stacks_load` from the ranks, call `sort(&ps)`, free the stacks. If the log failed, free it and return 0. Otherwise run `optimize_log` and hand the log back. Each strategy gets its own copy, so they never disturb each other.
2. **`race(in, pool, count, best)`.** Run pool[0] into best. For each other sorter, run it into cur; if cur is shorter, free best and keep cur, else free cur.
3. **`adaptive_pool`.** Always add `sort_insertion`. Add `sort_chunk` for the medium regime or `sort_radix` for the high regime. Add `sort_small` when n ≤ 5.
4. **`solve`.** If mistakes == 0 the input is already sorted: return an empty log (print nothing). A forced flag puts one sorter in the pool. Otherwise use the adaptive pool. Then race.
5. **Why the bound still holds:** the output is min(guarantee, challenger) ≤ guarantee, so each regime keeps its O(n²) / O(n√n) / O(n log n) promise.
6. **Test:** sorted input → no output; `--simple`, `--medium`, `--complex` each give the same op count as running that sorter alone; adaptive is never longer than the forced guarantee method on the same input.

**Learn first:** [Function pointers in C](https://www.geeksforgeeks.org/function-pointer-in-c/) · [Ownership of malloc'd memory (valgrind quick start)](https://valgrind.org/docs/manual/quick-start.html)

### Task 5.B — Tune and stress the strategies (Member B)

**Goal:** every strategy passes 1000 random runs per size with no KO and no leak.

**Steps:**

1. Run tests/run.sh for 3, 5, 100, 500 with each flag. Write down average and max ops in a table.
2. Try nearly-sorted inputs (sorted with 10 neighbour swaps) and reversed inputs. Check that adaptive picks insertion for low disorder.
3. Try small edge sizes: 1, 2, 3, 4, 6 numbers. Make sure no strategy loops forever when b or a is empty.
4. Run `valgrind --leak-check=full` on 500 numbers for each flag.

### Task 5.C — Finish together (both)

- [ ] `norminette` passes on every .c and .h (max 25 lines per function, 5 functions per file, no for loops)
- [ ] `make`, `make re` build with no warning; `make` twice prints nothing to relink
- [ ] No leaks with valgrind for push_swap, including on `Error` paths
- [ ] All Phase 1 error cases print `Error` on stderr only
- [ ] `--bench` does not change stdout
- [ ] README: description, instructions, algorithm explanations with complexity, results table, resources and AI-use section
- [ ] Defense practice: A explains the strategies, B explains the parser and log. Swap roles until each of you can explain any file.

**Learn first:** [Valgrind quick start](https://valgrind.org/docs/manual/quick-start.html) · [norminette](https://github.com/42School/norminette) · [WALKTHROUGH.md](WALKTHROUGH.md) (Part 3 has a rebuild order with a test after each step)

## Sources library

Every link from the tasks, grouped by topic. Read the ones for your next task before you start coding it.

| Topic | Source | Tasks |
| --- | --- | --- |
| push_swap overview | [Push_swap: the least amount of moves with two stacks (Medium)](https://medium.com/@jamierobertdawson/push-swap-the-least-amount-of-moves-with-two-stacks-d1e76a71789a) | 0.1, 3.B |
| push_swap overview | [Push swap tutorial (Medium, Ali Ogun)](https://medium.com/@ayogun/push-swap-c1f5d2d41e97) | 2.B |
| Visual debugging | [push_swap visualizer](https://github.com/o-reo/push_swap_visualizer) | 0.1, 2.A |
| Testing | [Push-Swap-Tester](https://github.com/gemartin99/Push-Swap-Tester) | 3.A |
| C basics | [Enums in C (cppreference)](https://en.cppreference.com/w/c/language/enum) · [switch](https://en.cppreference.com/w/c/language/switch) · [Include guards](https://en.wikipedia.org/wiki/Include_guard) | 0.2, 1.B |
| C basics | [Function pointers in C](https://www.geeksforgeeks.org/function-pointer-in-c/) | 0.2, 5.A |
| Memory | [malloc/free (cppreference)](https://en.cppreference.com/w/c/memory/malloc) · [Dynamic array](https://en.wikipedia.org/wiki/Dynamic_array) | 2.A |
| System calls | [write(2)](https://man7.org/linux/man-pages/man2/write.2.html) · [read(2)](https://man7.org/linux/man-pages/man2/read.2.html) · [Stream buffering (glibc)](https://www.gnu.org/software/libc/manual/html_node/Stream-Buffering.html) | 1.A, 2.A, 3.A |
| Parsing | [strtol man page](https://man7.org/linux/man-pages/man3/strtol.3.html) · [Integer overflow](https://en.wikipedia.org/wiki/Integer_overflow) · [Coordinate compression (ranks)](https://www.geeksforgeeks.org/coordinate-compression/) | 1.A |
| Data structures | [Stack](https://en.wikipedia.org/wiki/Stack_(abstract_data_type)) · [Circular buffer](https://en.wikipedia.org/wiki/Circular_buffer) · [Modular arithmetic](https://en.wikipedia.org/wiki/Modular_arithmetic) | 0.1, 1.B |
| Algorithms | [Radix sort](https://en.wikipedia.org/wiki/Radix_sort) · [Bitwise operations in C](https://en.wikipedia.org/wiki/Bitwise_operations_in_C) | 2.B |
| Algorithms | [Big-O cheat sheet](https://www.bigocheatsheet.com/) · [Integer square root](https://en.wikipedia.org/wiki/Integer_square_root) | 3.B |
| Algorithms | [LIS (cp-algorithms)](https://cp-algorithms.com/sequences/longest_increasing_subsequence.html) · [LIS (Wikipedia)](https://en.wikipedia.org/wiki/Longest_increasing_subsequence) · [Greedy algorithm](https://en.wikipedia.org/wiki/Greedy_algorithm) | 4.B |
| Algorithms | [Binary search](https://en.wikipedia.org/wiki/Binary_search_algorithm) · [Search in rotated sorted array (LeetCode 33)](https://leetcode.com/problems/search-in-rotated-sorted-array/) | 4.B |
| Measuring + optimizing | [Inversions](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)) · [Peephole optimization](https://en.wikipedia.org/wiki/Peephole_optimization) · [Two-pointer technique](https://www.geeksforgeeks.org/two-pointers-technique/) | 4.A |
| Shell | [Pipelines (bash)](https://www.gnu.org/software/bash/manual/html_node/Pipelines.html) · [Redirections (bash)](https://www.gnu.org/software/bash/manual/html_node/Redirections.html) · [shuf](https://man7.org/linux/man-pages/man1/shuf.1.html) | 3.A, 4.A |
| Build + teamwork | [GNU make manual](https://www.gnu.org/software/make/manual/make.html) · [Auto-dependency generation](https://make.mad-scientist.net/papers/advanced-auto-dependency-generation/) · [Git branching](https://git-scm.com/book/en/v2/Git-Branching-Basic-Branching-and-Merging) | 0.3 |
| Quality | [norminette](https://github.com/42School/norminette) · [Valgrind quick start](https://valgrind.org/docs/manual/quick-start.html) | 0.3, 5.A, 5.C |
| This repo | [WALKTHROUGH.md](WALKTHROUGH.md) (line-by-line code + rebuild order) · [README.md](../README.md) (algorithm proofs + results) | all |
