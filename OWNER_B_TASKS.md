# Owner B — Your Task Board

You write every line. I only tell you **what to do, in what order, and how to check it.**
Do the tasks in order. Do not start a task until the test of the previous one passes.

Rules (apply to every task):
- Norm: max 25 lines per function, max 5 functions per file, no `for`, no ternary, variables declared at the top of the function.
- Compile flags: `cc -Wall -Wextra -Werror -Iincludes`.
- Never change `includes/push_swap.h` alone. It is the contract with Member A.
- Strategies never print and never call `apply_op` directly. They call `emit(ps, op)` (Member A's function).
- After each task: write one line in the "Log" at the bottom (date, result, op counts).

Quick compile check for one file (no linking):
`cc -Wall -Wextra -Werror -Iincludes -c core/stack.c -o /dev/null`

---

## Task 0 — Warm-up (30 min, no code)

1. On paper, write the 11 instructions: `sa sb ss pa pb ra rb rr rra rrb rrr`.
2. Take stack a = `3 2 1` (top is 3). Apply by hand: `sa`, `pb`, `ra`, `rra`. Write a and b after each.
3. Sort `5 4 3 2 1` by hand. Count your moves. Remember the count.
4. Open `includes/push_swap.h`. Find `t_stack`. Write in your own words: what are `v`, `cap`, `top`, `size`?

**Done when:** you can say out loud "index i of the stack is `v[(top + i) % cap]`".

---

## Task 1.B — Circular stack + the 11 operations

Files to create, in this order: `core/stack.c`, `core/ops.c`, `core/op_names.c`, `core/stack_utils.c`.
The `core/` folder is empty on purpose. My old solution is in `_reference_1B/`. **Do not open it until you finish, or until you have been stuck for more than 30 minutes.**

### 1.B.1 — `core/stack.c`

Write these 5 functions, with the exact prototypes from the header:

1. `int st_at(const t_stack *s, int i)`
   Return the value at stack index `i`. Formula: `v[(top + i) % cap]`.
2. `void st_push(t_stack *s, int value)`
   a. Move `top` back by one with wrap-around: `top = (top - 1 + cap) % cap`.
   b. Write `value` at `v[top]`.
   c. `size++`.
3. `int st_pop(t_stack *s)`
   a. Save `v[top]`.
   b. Move `top` forward with wrap-around: `top = (top + 1) % cap`.
   c. `size--`. Return the saved value.
4. `int stacks_load(t_ps *ps, const int *ranks, int n)`
   a. `cap = n`, but at least 1 (malloc of 0 is a trap).
   b. `malloc` `ps->a.v` and `ps->b.v`, each `cap` ints.
   c. If either is NULL: call `stacks_free`, return 0.
   d. Set `cap`, `top = 0`, `size = 0` for both stacks.
   e. Push ranks from the **last to the first**, so `ranks[0]` ends on top of a.
   f. Return 1.
5. `void stacks_free(t_ps *ps)`
   `free` both arrays, set the pointers to NULL, set both sizes to 0. It must be safe to call twice.

**Check now:** compile check on `core/stack.c`.

### 1.B.2 — `core/ops.c`

Four static helper functions (the primitives). Each does **nothing** when the stack is too small.

1. `swap_top(t_stack *s)`: if size < 2 return. Pop two values, push them back in the opposite order.
2. `push_from(t_stack *dst, t_stack *src)`: if `src->size == 0` return. Then `st_push(dst, st_pop(src))`.
3. `rotate(t_stack *s)`: if size < 2 return. The top goes to the bottom.
   a. `value = st_pop(s)`. Now `size` is one smaller.
   b. The first free slot after the bottom is index `(top + size) % cap`. Write `value` there.
   c. `size++`.
4. `rrotate(t_stack *s)`: if size < 2 return. The bottom goes to the top.
   a. `value = st_at(s, size - 1)`.
   b. `size--` (drops the bottom).
   c. `st_push(s, value)`.

Then `void apply_op(t_stack *a, t_stack *b, t_op op)`:
- A `switch` on `op`, one call per case, so it stays under 25 lines.
- `OP_SS` is sa + sb. `OP_RR` is ra + rb. `OP_RRR` is rra + rrb.
- `OP_PA` pushes b → a. `OP_PB` pushes a → b.

**Check now:** compile check on `core/ops.c`.

### 1.B.3 — `core/op_names.c`

1. A `static const char *` array of 11 names, **in the same order as `enum e_op`**: `sa sb ss pa pb ra rb rr rra rrb rrr`.
2. `const char *op_name(t_op op)`: return the name, or `""` if `op` is out of range.

### 1.B.4 — `core/stack_utils.c`

1. `int st_find(const t_stack *s, int value)`: index of `value`, or -1.
2. `int st_index_of_min(const t_stack *s)`: index of the smallest value, or -1 if empty.
3. `int st_is_sorted(const t_stack *s)`: 1 if every element is smaller than the next. Empty and 1-element stacks count as sorted.

### 1.B.5 — Test

Run: `sh tests/b_test.sh`
Then: `sh tests/b_test.sh valgrind` (if valgrind is installed; on Windows use WSL).

**Done when:** it prints `ALL PASSED (0 failure(s))` and there is no leak. If it fails, the fuzz test names the op that diverged. Re-read that primitive.

---

## Task 2.B — Move helpers, small sort, radix

You need Member A's `emit()` to run sorters. Until A merges it, make your own stub.

### 2.B.0 — Test stub (write once, keep in `tests/`)

Create `tests/b_stub.c` with simplified versions of `log_init`, `log_add`, `log_free` and `emit` from the header. `emit` is `apply_op(&ps->a, &ps->b, op)` followed by `log_add`. A fixed array of 100000 ops is fine for the stub (A's real one grows).

Create `tests/b_sort.c` with a `main(argc, argv)`:
1. `argv[1]` picks the sorter (`small`, `radix`, `chunk`, `insertion`). The rest are the numbers.
2. Convert the numbers to ranks 0…n-1 (stub only: rank = count of smaller numbers, O(n²)).
3. `stacks_load`, then call the sorter.
4. Print the number of ops, and `OK` if `st_is_sorted(&ps.a) && ps.b.size == 0`, else `KO`.

Build: `cc -Wall -Wextra -Werror -Iincludes core/*.c strategies/*.c tests/b_stub.c tests/b_sort.c -o tests/.build/b_sort`

### 2.B.1 — `strategies/moves.c`

1. `void spin(t_ps *ps, int count, t_op up, t_op down)`: if `count > 0`, `emit(up)` that many times. If `count < 0`, `emit(down)` `-count` times.
2. `int rot_dist(const t_stack *s, int idx)`: if `idx <= size / 2` return `idx`, else `size - idx`.
3. `void bring_to_top(t_ps *ps, int on_b, int idx)`
   a. Pick the stack (`on_b`).
   b. Signed count: `idx` if `idx <= size / 2`, else `idx - size` (negative means rotate down).
   c. `spin` with `OP_RA / OP_RRA` for a, `OP_RB / OP_RRB` for b.
4. `void apply_move(t_ps *ps, t_move mv)`
   a. While `mv.ra > 0 && mv.rb > 0`: `emit(OP_RR)`, decrement both.
   b. While `mv.ra < 0 && mv.rb < 0`: `emit(OP_RRR)`, increment both.
   c. `spin` what is left for a, then for b.

### 2.B.2 — `strategies/sort_small.c`

1. `void sort_three(t_ps *ps)` (a has exactly 3 elements)
   a. Find where the biggest is. On top → `ra`. In the middle → `rra`.
   b. Then if `st_at(a,0) > st_at(a,1)` → `sa`.
   At most 2 ops.
2. `void sort_small(t_ps *ps)`
   a. If a has 1 element, or is already sorted: return.
   b. While `a.size > 3`: `bring_to_top` the minimum (`st_index_of_min`), then `pb`.
   c. If a has 2 elements: `sa` if needed. If 3: `sort_three`.
   d. `pa` until b is empty.
   Careful: size 2 must not enter `sort_three`.

**Test:** try all 120 orders of 5 numbers. Every one must print `OK` with **≤ 10 ops** (the subject allows 12).

### 2.B.3 — `strategies/sort_radix.c`

`void sort_radix(t_ps *ps)`. Ranks are 0…n-1, so there are no negatives.
1. `n = ps->a.size`. If a is sorted, return.
2. For `bit = 0` while `((n - 1) >> bit) != 0`:
   a. Repeat n times: look at `st_at(&ps->a, 0)`. If `(value >> bit) & 1` → `emit(OP_RA)`, else `emit(OP_PB)`.
   b. Then `pa` until b is empty.
3. Split it into two functions to respect 25 lines (for example `radix_pass(ps, bit, n)`).

**Test:** random 100 numbers → `OK`, about **1005 ops**. Random 500 → `OK`, about **6730 ops**. Generate numbers with `shuf -i 0-9999 -n 100 | tr '\n' ' '`.

**Done when:** all 120 perms of 5 are OK with ≤ 10 ops, and 100 and 500 random are OK for 50 runs each.

---

## Task 3.B — Chunk sort

File: `strategies/sort_chunk.c`. Target: about 570 ops for 100, about 5000 for 500.

1. `static int isqrt(int n)`: integer loop, `r = 0; while ((r + 1) * (r + 1) <= n) r++`.
2. Width `w = 3 * isqrt(n)`, at least 1. (Try 2 and 4 later to see why 3 wins.)
3. `push_chunk(ps, lo, hi)`. Repeat until every rank in `[lo, hi)` has left a:
   a. Look at the top value `v` of a.
   b. If `v` is in `[lo, hi)`: `pb`. If it is also in the lower half of the chunk (`v < lo + w / 2`): then `rb`.
   c. Otherwise: `ra`.
   d. Count how many you still need and stop at 0. Do not stop on a's size.
4. Main loop in `sort_chunk`: `lo = 0; lo < n; lo += w` → `push_chunk(ps, lo, min(lo + w, n))`. Now a is empty.
5. Pull back. b holds ranks 0…size-1, so the max is `size - 1`.
   a. `imax = st_find(b, size - 1)`, and `inext = st_find(b, size - 2)` (only if size ≥ 2).
   b. If `inext` is cheaper (`rot_dist`) than `imax`: `bring_to_top` next, `pa`, `bring_to_top` max, `pa`, `sa`. Otherwise: `bring_to_top` max, `pa`.
   c. Repeat until b is empty.

**Test:** 100 and 500 random, 50 runs each, all `OK`. Write down the average. Then change the 3 to 2 and 4 and record those numbers too.

---

## Task 4.B — LIS + greedy insertion

Files: `strategies/lis.c`, `strategies/insert_plan.c`, `strategies/sort_insertion.c`.
Target: under 700 ops for 100, under 5500 for 500.

### 4.B.1 — `int *lis_keep(const t_stack *a, int *kept)`
1. Start at `imin = st_index_of_min(a)`. Build `seq[k] = st_at(a, (imin + k) % size)` for k = 0…size-1. This reads the stack as a circle that starts at the minimum.
2. DP: `len[k] = 1`, `prev[k] = -1`. For each `k`, for each `p < k`: if `seq[p] < seq[k]` and `len[p] + 1 > len[k]`, update both.
3. Take the `k` with the biggest `len`. Walk `prev` backwards and set `keep[seq[x]] = 1`.
4. `keep` is an int array of size `size`, indexed by **value** (ranks). Return it and set `*kept` to the count. Free the temporary arrays. Return NULL on malloc failure.

### 4.B.2 — `strategies/insert_plan.c`
1. `int insert_pos(const t_stack *a, int x, int imin)`: a is a rotated sorted circle that starts at `imin`. Binary-search over `k = 0…size-1` on `st_at(a, (imin + k) % size)` for the smallest value bigger than `x`. If none is bigger, the position is `imin`. Return its **stack index**.
2. `t_move plan_move(const t_ps *ps, int j, int imin)`: element `j` of b must go onto a.
   a. `ia = insert_pos(a, st_at(b, j), imin)`.
   b. Try four options: both up (`ra = ia`, `rb = j`, cost is the max), both down (`ra = ia - size_a`, `rb = j - size_b`, cost is the max of the absolute values), a up + b down, a down + b up (cost is the sum).
   c. Return the cheapest as a `t_move` with its `cost`.

### 4.B.3 — `strategies/sort_insertion.c`
1. `keep = lis_keep(&ps->a, &kept)`. If NULL, return (do nothing).
2. Push the non-kept values: while a still has a non-kept value, bring the nearest one to the top (look from both ends) and `pb`. Optional: `rb` when the value is in the lower half of all ranks.
3. Greedy loop: while b is not empty, `imin = st_index_of_min(a)`, loop over every `j`, call `plan_move`, and keep the cheapest. Skip `j` when `rot_dist(b, j)` alone is already ≥ the best cost. Then `apply_move` and `pa`.
4. Finish: `bring_to_top(a, min)`. Free `keep`.

**Test:** 100 and 500 random, 50 runs each, all `OK`. Record the average and max.

---

## Task 5.B — Tune and stress

1. For sizes 1, 2, 3, 4, 5, 6, 100, 500 and each sorter: 1000 random runs, no `KO`.
2. Nearly sorted input (sorted plus 10 neighbour swaps) and reversed input: record the op counts per sorter.
3. Sizes 1 and 2: no sorter may loop forever or crash.
4. `valgrind --leak-check=full` on 500 numbers for each sorter: 0 leaks, 0 errors.
5. Fill the table below.

1000 random runs per cell, no KO and no leak anywhere:

| Sorter | n=5 avg/max | n=100 avg/max | n=500 avg/max |
| --- | --- | --- | --- |
| small | 7 / 10 | 1456 / 1728 | 32287 / 35102 |
| radix | 24 / 25 | 1084 / 1084 | 6784 / 6784 |
| chunk | 13 / 16 | 602 / 655 | 5242 / 5479 |
| insertion | 7 / 12 | 537 / 650 | 4447 / 5161 |

Nearly sorted (sorted plus 10 neighbour swaps, 200 runs) and reversed, average ops:

| Sorter | near n=100 | near n=500 | reversed n=100 | reversed n=500 |
| --- | --- | --- | --- | --- |
| small | 211 | 1013 | 293 | 1493 |
| radix | 1084 | 6784 | 1084 | 6784 |
| chunk | 324 | 1572 | 500 | 3603 |
| insertion | 181 | 866 | 299 | 1499 |

Chunk width (3.B step 2), average ops on random input:

| Width | n=100 | n=500 |
| --- | --- | --- |
| 2 × isqrt(n) | 618 | 5470 |
| 3 × isqrt(n) | 602 | 5245 |
| 4 × isqrt(n) | 634 | 5428 |

3 wins at both sizes. A fixed-width sweep (n=100: 14 to 36, n=500: 40 to 100) bottoms out at 26 to 30 and 60 to 70, so `3 * isqrt(n)` is already at the minimum. Narrow chunks make too many trips through a, and wide ones leave b too disordered to pull back cheaply.

---

## Log

| Task | Date | Result | Notes |
| --- | --- | --- | --- |
| 0 | | | |
| 1.B | 2026-12-11 | ALL PASSED (0 failure(s)) | valgrind not installed on this machine, only the harness's own leak counter was checked |
| 2.B | 2026-12-11 | all OK, no KO | small: 120 perms of 5 max 10 ops. radix: n=100 1084 ops, n=500 6784 ops (50 runs each, same count every run). Run with `sh tests/b_stage2.sh` |
| 3.B | 2026-12-28 | all OK, no KO | chunk: n=100 avg 602 max 655, n=500 avg 5242 max 5479 (1000 runs each). Plan said about 570 and 5000, so it is a little above. Width 3 beats 2 and 4. Pull-back recomputes the max index after the first `pa` |
| 4.B | 2026-12-28 | all OK, no KO | insertion: n=100 avg 537 max 650, n=500 avg 4447 max 5161. Under the 700 / 5500 targets. The optional `rb` for lower-half values saves about 580 ops at n=500 (5025 without it, 4449 with it) |
| 5.B | 2026-12-28 | no KO, no leak | `sh tests/b_stage5.sh` (92 rows). Sizes 0 to 6, 100, 500 x 1000 random runs, near-sorted, reversed, sorted: all OK. valgrind 3.22 in WSL (distro UbuntuVg): 0 errors, 0 leaks for every sorter at n=500 and for the 1.B harness. norminette: all of `strategies/` OK |
