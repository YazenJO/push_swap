*This project has been created as part of the 42 curriculum by yabusher, malquran.*

# push_swap

## Description

`push_swap` sorts a list of integers using two stacks, `a` and `b`, and only 11 allowed operations. The program prints the operations it chose, one per line. The goal is to print as few as possible.


| Operation         | Effect                                              |
| ----------------- | --------------------------------------------------- |
| `sa` `sb` `ss`    | Swap the top two numbers of `a`, of `b`, or of both |
| `pa` `pb`         | Move the top number of `b` to `a`, or of `a` to `b` |
| `ra` `rb` `rr`    | Rotate up: the top number goes to the bottom        |
| `rra` `rrb` `rrr` | Rotate down: the bottom number goes to the top      |

At the start all the numbers are in `a`. At the end `a` must be sorted with the smallest number on top, and `b` must be empty.

## Instructions

### Build

```sh
make          # build push_swap
make clean    # remove the object files
make fclean   # remove the object files and the program
make re       # rebuild everything
```

### Run

```sh
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] numbers...
```

```console
$ ./push_swap 2 1 3
sa
$ ./push_swap "3 2" 1
ra
sa
```


| Flag         | Effect                                                  |
| ------------ | ------------------------------------------------------- |
| `--simple`   | Force the insertion sort                                |
| `--medium`   | Force the chunk sort                                    |
| `--complex`  | Force the radix sort                                    |
| `--adaptive` | Choose from the disorder of the input (default)         |
| `--bench`    | Also print statistics on stderr; stdout does not change |

`--bench` prints the disorder, the strategy with its complexity, and the number of operations:

```console
$ ./push_swap --bench 5 2 4 1 3 > /dev/null
[bench] disorder: 70.00%
[bench] strategy: Adaptive / O(n*log(n))
[bench] total_ops: 8
[bench] sa: 0 sb: 0 ss: 0 pa: 2 pb: 2 ra: 1 rb: 0 rr: 0 rra: 2 rrb: 0 rrr: 1
```

The program prints `Error` on stderr for a value that is not an integer or does not fit in an `int`, a duplicate, an empty argument, an unknown flag, or two different strategy flags. It prints nothing when there are no numbers or when they are already sorted.

### Check a result

With the checker provided by 42:

```sh
ARG=$(shuf -i 0-9999 -n 100 | tr '\n' ' ')
./push_swap $ARG | ./checker_linux $ARG    # OK
./push_swap $ARG | wc -l                   # number of operations
```

## How it works

1. **Parse.** The arguments are checked, then each number is replaced by its rank, from 0 to n-1. The sorters only see ranks: they are never negative and have no gaps.
2. **Measure the disorder.** This is the share of pairs that are in the wrong order: 0 for a sorted list, 1 for a reversed one.
3. **Sort on a copy.** A sorter never prints. It calls `emit()`, which runs the operation and saves it in a log.
4. **Optimize the log.** Neighbours that cancel out are removed (`pa pb`, `ra rra`), and neighbours that can be combined are merged (`ra rb` becomes `rr`).
5. **Print** the log with one `write`.

Each stack is a circular array, so every operation takes constant time: a rotation moves an index and at most one number instead of shifting the whole array.

## Algorithms

Complexity here means the number of push_swap operations. The stacks and the other work arrays use O(n) memory; the log grows with the number of operations.

### Simple: LIS and cheapest insertion, O(n²)

The longest increasing subsequence (LIS) of `a` is already in the right order, so those numbers stay. The others go to `b`. Then, at each step, the program computes the cost of putting each number of `b` in its place in `a`, and moves the cheapest one. Rotations in the same direction are shared with `rr` and `rrr`.

To find the LIS, `a` is read as a circle starting from its smallest number. Going from the last number to the first, the program computes how many numbers can stay if the sequence starts there. One more pass from the smallest number then picks one number for each length. This takes O(n²) comparisons but no operations.

There are at most n insertions, and each one needs at most about n rotations, so the worst case is O(n²).

**Why this one:** it is short in practice, because sorted parts of the input cost nothing and both stacks rotate together.

### Medium: chunks, O(n√n)

The ranks are cut into chunks of width `w = 3 * √n`. Each chunk is pushed to `b`, with its smaller half rotated to the bottom. Then the largest numbers are pulled back to `a` first.

Pushing needs up to n rotations for each of the n/w chunks. Pulling needs about w rotations for each number. The total, n²/w + n·w, is O(n√n) when w is a multiple of √n.

**Why 3:** we measured other multipliers, and 3 gave the fewest operations for both 100 and 500 numbers.

### Complex: binary radix sort, O(n log n)

The sort handles one bit of the ranks at a time, starting from the lowest. If the bit is 1 the number stays in `a` (`ra`); if it is 0 it goes to `b` (`pb`). Then everything returns to `a`.

There are ⌈log₂ n⌉ passes of at most 2n operations, so the worst case is 2n⌈log₂ n⌉.

**Why this one:** its bound holds for every input, and it only needs to look at the top number.

### Adaptive: the default


| Disorder              | Guaranteed method | Bound      |
| --------------------- | ----------------- | ---------- |
| Below 0.2             | Insertion         | O(n²)     |
| From 0.2 to below 0.5 | Chunks            | O(n√n)    |
| 0.5 and above         | Radix             | O(n log n) |

The guaranteed method runs on one copy of the stacks and the insertion sort on another. The shorter result is printed, so the output is never longer than the guaranteed method and the bound still holds. For 5 numbers or fewer, a dedicated small sort also competes.

**Why these limits:** a nearly sorted list has a long LIS, so few numbers have to move and insertion is enough. The more disorder there is, the stronger the bound needs to be. The limits are compared with integers, which avoids rounding errors.

## Results

Average and maximum number of operations on 300 random inputs per size. Every output was checked and sorted the input.


| Strategy           | 5 numbers (avg / max) | 100 numbers (avg / max) | 500 numbers (avg / max) |
| ------------------ | --------------------- | ----------------------- | ----------------------- |
| Adaptive (default) | 6 / 9                 | 529 / 645               | 4429 / 5077             |
| Simple             | 7 / 11                | 528 / 634               | 4428 / 4916             |
| Medium             | 12 / 16               | 578 / 625               | 5080 / 5313             |
| Complex            | 12 / 17               | 1005 / 1026             | 6729 / 6748             |

Each row was measured on its own random inputs.

For the default mode, all 120 orders of 5 numbers were also tested: the maximum is 9 operations.

## Project structure


| Folder        | Content                                                                |
| ------------- | ---------------------------------------------------------------------- |
| `includes/`   | Types and prototypes shared by the whole project                       |
| `core/`       | Parsing, stacks and the 11 operations                                  |
| `engine/`     | `main`, operation log, disorder, optimizer, strategy choice, `--bench` |
| `strategies/` | Move helpers and the sorting algorithms                                |

## Contributions


| Login    | Responsible for                                                                                                                           |
| -------- | ----------------------------------------------------------------------------------------------------------------------------------------- |
| malquran | Input and engine: parsing, operation log, output, `main`                                                                                  |
| yabusher | Stacks, the 11 operations and the sorting strategies; completion of the engine (disorder, optimizer, `--bench`, `solve`) and the Makefile |

## Resources

- [Push_swap: the least amount of moves with two stacks](https://medium.com/@jamierobertdawson/push-swap-the-least-amount-of-moves-with-two-stacks-d1e76a71789a)
- [Longest increasing subsequence](https://cp-algorithms.com/sequences/longest_increasing_subsequence.html)
- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort)
- [Circular buffer](https://en.wikipedia.org/wiki/Circular_buffer)
- [Inversions](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics))
- [Peephole optimization](https://en.wikipedia.org/wiki/Peephole_optimization)

### Use of AI

We used Claude (Anthropic) for these parts:

- **Planning:** the team plan, and splitting the work into tasks.
- **Testing:** test programs and scripts, and the measurements in the results table.
- **Learning and documentation:** the explanation pages in `docs/`, step-by-step explanations of the algorithms, and this README.
