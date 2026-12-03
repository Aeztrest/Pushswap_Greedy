*This project has been created as part of the 42 curriculum by ezakyure, nbay.*

# push_swap

## Description

`push_swap` receives a list of integers (stack `a`, first argument on top)
and prints, on the standard output, a sequence of operations of the
Push_swap language (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`,
`rrb`, `rrr`) that sorts them in ascending order using only two stacks,
with as few operations as possible.

The binary embeds four strategies, selectable at runtime:

| flag         | strategy                              | operations (worst case) |
|--------------|---------------------------------------|-------------------------|
| `--simple`   | insertion sort adaptation             | O(n^2)                  |
| `--medium`   | chunked greedy insertion              | O(n * sqrt(n))          |
| `--complex`  | greedy insertion guarded by radix sort| O(n log n)              |
| `--adaptive` | picks one of the above from the disorder of the input (default) |

The disorder of the input is measured before any move, exactly as defined
in the subject: the fraction of pairs `(i < j)` with `a[i] > a[j]`
(0 = sorted, 1 = reverse sorted).

## Instructions

Build (uses `cc -Wall -Wextra -Werror`, no relink):

```sh
make
```

Run:

```sh
./push_swap 2 1 3 6 5 8          # adaptive strategy (default)
./push_swap --simple 5 4 3 2 1   # force the O(n^2) strategy
./push_swap --medium 5 4 3 2 1   # force the O(n sqrt n) strategy
./push_swap --complex 5 4 3 2 1  # force the O(n log n) strategy
./push_swap "3 2 1" 0            # numbers may be grouped in one argument
```

Flags come first, before the numbers; a flag given twice is an error.
Invalid input (non integers, values outside the `int` range, duplicates,
empty arguments) prints `Error` on stderr and exits with status 1. With no
numbers at all the program prints nothing.

Benchmark mode (`--bench`) writes, on stderr only, the disorder, the
strategy used with its complexity class, the total number of operations
and the count of each operation:

```sh
$ ./push_swap --bench 4 67 3 87 23 > /dev/null
disorder: 40.00%
strategy: adaptive -> medium (O(n * sqrt(n)))
operations: 8
sa=0 sb=0 ss=0 pa=2 pb=2 ra=3 rb=0 rr=0 rra=1 rrb=0 rrr=0
```

Check the output with the provided checker:

```sh
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_linux $ARG
```

Other Makefile rules: `clean`, `fclean`, `re`.

## Source layout

| file              | role                                                     |
|-------------------|----------------------------------------------------------|
| `main.c`          | disorder, strategy selection, program flow               |
| `parse.c`         | flags, argument walk, error handling                     |
| `parse_utils.c`   | strict integer parsing, token counting, duplicates       |
| `stack.c`         | ranks, allocation, reset and release of the two stacks   |
| `ops.c`           | the eleven operations (apply, count, print)              |
| `moves.c`         | rotation costs and insertion positions                   |
| `sort_utils.c`    | `is_sorted`, min/max, sort of three, chunk count         |
| `sort_simple.c`   | simple strategy                                          |
| `sort_greedy.c`   | greedy engine of the medium and complex strategies       |
| `sort_complex.c`  | radix sort and the complex strategy                      |
| `bench.c`         | `--bench` output                                         |
| `utils.c`         | small write helpers                                      |

## Technical choices

* **Arrays, not lists.** Each stack is an `int` array whose index 0 is
  the top. Rotations and pushes shift the array, which costs O(n) CPU
  per operation; with at most a few thousand operations this is
  negligible, and it keeps the code to one data structure.
* **Ranks.** Before sorting, every value is replaced by its rank
  (0 for the smallest, n-1 for the largest). Sorting the ranks sorts the
  values, chunk boundaries become trivial and radix sort gets the compact
  keys it needs.
* **One entry point for operations.** `do_op()` applies an operation,
  counts it and prints it, unless the program is in silent mode (used by
  the complex strategy, see below). Nothing else touches the stacks.

## Algorithms

All complexities below count Push_swap operations, as the subject
requires, not CPU time. Space is O(n) for every strategy: the two stacks
and the rank array.

### Simple, O(n^2): insertion sort adaptation

Every element is taken from the top of `a` and inserted at its place in
`b`, which is kept sorted (largest on top) by rotating it in the cheaper
direction. When `a` is empty, `b` is rotated so that its maximum is on top
and pushed back on `a`.

*Upper bound.* An insertion costs at most `|b| / 2` rotations plus one
`pb`, so the whole pass costs at most `n^2 / 4 + n`; the final alignment
and the `n` `pa` add `n / 2 + n`. Total: O(n^2).

*Why it fits low disorder.* Rotating `b` from the previous insertion point
to the new one only passes over elements whose value lies between two
consecutive input values; each of those is an inversion of the input. The
cost is therefore at most `2n + 2 * inversions`, i.e. O(n + I) like the
classical insertion sort. On a sorted input nothing is printed at all.

### Medium, O(n * sqrt(n)): chunked greedy insertion

The ranks are split into `max(4, sqrt(n) / 5)` consecutive chunks of size
`s`. All elements but three are pushed to `b` in the order of the chunks:
at each step the candidates are the elements of `a` that belong to the
current chunk or to the next two, and the candidate whose move is the
cheapest is pushed. A move rotates `a` to bring the element on top and
rotates `b` so that the element lands at its sorted place (`b` is kept
circularly sorted, largest on top); when both rotations go the same way
they are merged into `rr`/`rrr`, so the cost of a move is
`max(|rot_a|, |rot_b|)` or `|rot_a| + |rot_b|`. The three elements left in
`a` are sorted with at most two operations, then `b` is pushed back: each
element goes right above its successor in `a`, and `a` is finally rotated
to put the smallest rank on top.

*Upper bound.* Because `b` receives the chunks in increasing order, the
insertion point of a candidate is always among the elements of the last
three chunks pushed, so rotating `b` costs at most `3s = O(sqrt(n))` per
element: `O(n sqrt(n))` in total. Collecting the elements of one chunk
costs about one turn of `a` (the greedy never pays more than reaching the
nearest candidate), that is O(n) per chunk and `O(n sqrt(n))` for the
`sqrt(n) / 5` chunks. The way back is O(n): `b` is sorted, so each element
is inserted right next to the previous one, at most three rotations away
(the three elements that stayed in `a`), plus one final alignment of at
most `n / 2` rotations. Total: `O(n sqrt(n))`.

### Complex, O(n log n): greedy insertion guarded by radix sort

The complex strategy uses the same greedy engine with a single chunk
(every element is a candidate), which is what gives the best operation
counts in practice. Its worst case, however, is quadratic. To honour the
O(n log n) class the strategy is a *portfolio*: the greedy sort is first
run silently (nothing printed, operations only counted). If its count is
within the radix bound `2n * ceil(log2 n)`, the stacks are reset and the
greedy sort is run again, printing. Otherwise the stacks are reset and an
LSD radix sort on the ranks is printed instead.

*Radix sort.* For each bit of the rank, from the least significant one,
the elements of `a` whose bit is 0 are pushed to `b` and the others are
rotated to the bottom; `b` is then pushed back on top of `a`. Each pass is
stable and costs at most `2n` operations (one `pb` or `ra` per element,
one `pa` per element of `b`); there are `ceil(log2 n)` passes, and a pass
is skipped as soon as `a` is sorted.

*Upper bound.* Whatever branch is printed, the output never exceeds
`2n * ceil(log2 n)` operations: O(n log n). For the input sizes of the
benchmark the greedy branch is always the one printed (about 560
operations for 100 numbers, 5150 for 500, far below the bounds of 1400
and 9000).

### Adaptive (default)

The adaptive strategy measures the disorder `d` once and dispatches:

| regime                | strategy | class            |
|-----------------------|----------|------------------|
| `d < 0.2`             | simple   | O(n^2)           |
| `0.2 <= d < 0.5`      | medium   | O(n * sqrt(n))   |
| `d >= 0.5`            | complex  | O(n log n)       |

*Rationale.* The thresholds are the ones required by the subject, and they
match what each method is good at. At low disorder the number of
inversions `I = d * n(n-1)/2` is small and the simple strategy costs about
`2n + 2I` operations, so a quadratic method is affordable; its cost grows
linearly with `I`, which is exactly why it must not be used once the input
gets messy. In the middle regime the chunked greedy keeps the cost bounded
by `O(n sqrt(n))` whatever the input looks like, while still exploiting the
remaining order (about 4000 operations for 500 numbers at `d = 0.3`,
against 5400 for random input). At high disorder nothing can be assumed
about the input, so the strategy with the best asymptotic guarantee is
used.

### Typical operation counts

Average over 20 random inputs (`seq -5000 5000 | shuf -n N`):

| strategy  | 100 numbers | 500 numbers |
|-----------|-------------|-------------|
| simple    | ~1500       | ~32000      |
| medium    | ~590        | ~5400       |
| complex   | ~560        | ~5150       |
| adaptive  | ~575        | ~5300       |

Random inputs have a disorder close to 0.5, so the adaptive strategy
splits them between the medium and the complex strategies. The subject's
thresholds are 700 / 5500 for "excellent".

## Resources

* 42's `push_swap` subject (operations, disorder metric, benchmarks).
* [Big-O notation](https://en.wikipedia.org/wiki/Big_O_notation)
* [Insertion sort](https://en.wikipedia.org/wiki/Insertion_sort) and its
  O(n + inversions) behaviour on nearly sorted input.
* [Radix sort](https://en.wikipedia.org/wiki/Radix_sort) (LSD variant).
* The "Turk algorithm" write-ups commonly shared among 42 students, which
  describe the cost-based greedy insertion between two stacks.

**AI usage.** An AI assistant (Claude Code) was used to rewrite a first,
much larger version of this project into the present simplified one:
replacing the linked-list stacks and their mirrored array copy by a single
array representation, merging the per-operation files into `ops.c`,
designing the chunk window of the medium strategy and the radix guard of
the complex strategy, measuring operation counts to tune the chunk count,
and drafting this README. Every generated change was rebuilt, checked with
`norminette`, run against the subject's examples, the provided
`checker_linux`, a 175-case tester and `valgrind` by the learners before
being kept.
