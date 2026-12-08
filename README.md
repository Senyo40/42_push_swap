*This project has been created as part of the 42 curriculum by ragliga, mstroher.*

# push_swap

## Description

`push_swap` sorts a list of integers using two stacks (`a` and `b`) and a limited set of operations:

| Operation | Effect |
|---|---|
| `sa` / `sb` / `ss` | swap the first two elements of `a` / `b` / both |
| `pa` / `pb` | move the top element of `b` to `a` / of `a` to `b` |
| `ra` / `rb` / `rr` | rotate `a` / `b` / both up by one (first becomes last) |
| `rra` / `rrb` / `rrr` | rotate `a` / `b` / both down by one (last becomes first) |

The program prints, on the standard output, a sequence of operations that sorts stack `a` in ascending order (smallest number on top), with stack `b` empty at the end.

The goal of the project is to explore algorithmic complexity in a concrete way. The binary contains four strategies:

- a **simple** O(n²) algorithm,
- a **medium** O(n√n) algorithm,
- a **complex** O(n log n) algorithm,
- an **adaptive** algorithm that chooses one of the three above based on how disordered the input is.

All complexities are expressed in **number of push_swap operations generated**, not in CPU time of an array-based sort.

## Instructions

### Compilation

```bash
make        # builds ft_printf, then push_swap
make clean  # removes object files
make fclean # removes object files and binaries
make re     # fclean + all
```

The project is compiled with `cc -Wall -Wextra -Werror`.

### Usage

```bash
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <numbers...>
```

- Numbers can be given as separate arguments or inside one quoted string: `./push_swap 3 2 1` and `./push_swap "3 2 1"` are equivalent. The first number is the top of the stack.
- Flags must come **before** the numbers.
- `--adaptive` is the default when no strategy flag is given. Only one strategy flag can be used at a time.
- With no arguments, the program prints nothing and exits.

### Examples

```bash
./push_swap 2 1 3 6 5 8
./push_swap --complex 4 67 3 87 23 | ./checker_linux 4 67 3 87 23
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' '); ./push_swap $ARG | wc -l
```

### Benchmark mode

`--bench` prints statistics on **stderr** after sorting. The operations are still printed on **stdout**, so the two can be separated:

```bash
./push_swap --bench $ARG > /dev/null                         # metrics only
./push_swap --bench $ARG 2> bench.txt | ./checker_linux $ARG  # check + save metrics
```

The benchmark shows:
- the count of each operation (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`),
- the strategy used and its complexity class,
- the disorder of the input, as a percentage with two decimals,
- the total number of operations.

### Errors

`Error` followed by a newline is printed on **stderr** when:
- an argument is not an integer (`1 a 2`, `1-2`, `+`, ...),
- a number is outside the `int` range,
- a number appears twice (`1 +1`, `0 -0`),
- an argument is empty or only contains spaces (`""`, `" "`),
- a flag is unknown, or two strategy flags are given.

## Algorithms

### Disorder metric

Before any operation is performed, we compute the **disorder** of stack `a`: the number of pairs `(i, j)` with `i < j` and `a[i] > a[j]` (inversions), divided by the total number of pairs `n(n-1)/2`.
- `0` means the stack is already sorted.
- `1` means it is sorted in reverse order.
- A random list is around `0.5`.

If the stack is already sorted, nothing is printed.

### Small inputs (n ≤ 5)

The simple, medium and complex strategies all use dedicated routines for very small inputs:
- **3 elements**: put the maximum at the bottom (`ra` or `rra`), then `sa` if needed. This takes at most 2 operations.
- **4–5 elements**: push the minimum to `b` (taking the shortest rotation direction) until 3 elements remain, sort them, then push back with `pa`. This takes at most 10 operations for 5 elements.

### 1. Simple — Bubble sort adaptation, O(n²)

Bubble sort performed directly on stack `a`:
- **One pass**: compare the top two elements and `sa` if they are out of order, then `ra`. This is repeated `n-1` times, followed by one extra `ra` so that the stack returns to its starting rotation. Each pass moves the largest unplaced element to its final position.
- **Early exit**: the algorithm stops as soon as a pass makes no swap.

**Complexity**
- One pass costs at most `(n-1)` `sa` + `n` `ra`, i.e. at most `2n-1` operations.
- There are at most `n-1` passes.
- Total: **O(n²)** operations. Extra memory: **O(n)** (the two stacks).

### 2. Medium — Bucket (chunk) sort, O(n√n)

1. **Index compression**: values are replaced by their rank `0 … n-1` (taken from a sorted copy of the input) and restored at the end.
2. **Bucketing**: the ranks are split into `k = ⌊√n⌋` buckets of about `√n` consecutive ranks each.
3. **Push to `b`**: for each bucket in increasing order, while stack `a` still contains a value of that bucket, we `pb` if the top belongs to the bucket and `ra` otherwise.
4. **Push back to `a`**: repeatedly find the maximum of `b`, bring it to the top with `rb` or `rrb` (shortest direction), and `pa`.

**Complexity**
- Step 3 scans `a` at most once per bucket, i.e. at most `n` rotations per bucket, so at most `k · n = n√n` operations.
- In step 4, the maximum of `b` always belongs to the most recently pushed bucket, which sits close to the top or bottom of `b`. Reaching it costs O(√n) rotations, which gives O(n√n) operations for `n` elements.
- Total: **O(n√n)** operations. Extra memory: **O(n)** (sorted copy of the input).

### 3. Complex — LSD Radix sort, O(n log n)

1. **Index compression**: values are replaced by their rank `0 … n-1`. All ranks are non-negative, so they can be processed bit by bit.
2. **One pass per bit**, from the least significant bit to the most significant one: for each of the `n` elements, `pb` if the current bit is `0`, `ra` otherwise. Then everything is pushed back to `a` with `pa`.
3. After the last bit, `a` is sorted, and the original values are restored.

**Complexity**
- There are `⌈log₂ n⌉` bits to process.
- Each pass costs `n` operations (`pb` or `ra`) plus at most `n` `pa`.
- Total: **O(n log n)** operations. Extra memory: **O(n)** (rank map).

### 4. Adaptive

The adaptive strategy measures the disorder `d` first, then chooses:

| Disorder | Method | Complexity |
|---|---|---|
| `d < 0.2` | Simple (bubble sort) | O(n²) |
| `0.2 ≤ d < 0.5` | Medium (bucket sort) | O(n√n) |
| `d ≥ 0.5` | Complex (radix sort) | O(n log n) |

**Why these thresholds**
- We use the thresholds required by the subject, and they match the behaviour of each method:
  - **Low disorder (`d < 0.2`)**: the list is mostly sorted. Bubble sort with early exit stops after a small number of passes when every element is close to its final place.
  - **Medium disorder**: bucket sort only needs the input to be roughly grouped. Its cost depends on the number of buckets, not on the exact order.
  - **High disorder (`d ≥ 0.5`)**: random and reversed inputs fall in this range. Radix sort costs the same amount whatever the order of the input, and it has the best worst-case bound.

**Upper bounds**
- The adaptive strategy runs exactly one of the three methods, so its cost is bounded by the method selected for each regime: O(n²), O(n√n) or O(n log n).
- Computing the disorder costs no operation (it is done before any move). Extra memory stays **O(n)**.

**Known limitation**
- The number of bubble sort passes depends on how far an element has to travel towards the top of the stack, not only on the global disorder.
- For example, a sorted list with its smallest value moved to the bottom has a disorder close to 0, but still needs about `n` passes, i.e. about `n²` operations. This respects the O(n²) bound required for the low-disorder regime, but it is far from optimal.

### Measured performance (random inputs)

| Strategy | 100 numbers | 500 numbers |
|---|---|---|
| `--simple` | ~11 700 | ~290 000 |
| `--medium` | ~810 | ~8 300 |
| `--complex` | 1 084 | 6 784 |

## Project structure

| Folder | Content |
|---|---|
| `parser/` | argument parsing, flag handling, error checking |
| `operation/` | the 11 push_swap operations |
| `algorithm/simple/` | bubble sort |
| `algorithm/medium/` | bucket sort |
| `algorithm/complex/` | radix sort |
| `small_sort/` | sort for 3 and 5 elements, complex strategy entry point |
| `selection_and_bench/` | strategy selection and `--bench` output |
| `utils/` | disorder computation, `ft_split`, stack initialisation |
| `ft_printf/` | our own `ft_printf` |

## Contributions

- **mstroher**: sorting algorithms (simple, medium, complex, small sorts) and the push_swap operations.
- **ragliga**: parser and error handling, strategy selection and benchmark mode, utilities (disorder, split, stack initialisation), `ft_printf`.

Both of us reviewed the whole codebase and can explain every part of it.

## Resources

- [Bubble sort — Wikipedia](https://en.wikipedia.org/wiki/Bubble_sort)
- [Bucket sort — Wikipedia](https://en.wikipedia.org/wiki/Bucket_sort)
- [Radix sort — Wikipedia](https://en.wikipedia.org/wiki/Radix_sort)
- [Big O notation — Wikipedia](https://en.wikipedia.org/wiki/Big_O_notation)
- [Inversion (discrete mathematics) — Wikipedia](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)) — basis of the disorder metric
- The push_swap subject (42)

### Use of AI

We used AI as a **tutor**:
- to have sorting algorithms and complexity classes explained in the push_swap operation model,
- to review our code and get test ideas (edge cases, output streams, memory). We wrote and applied the corrections ourselves, and checked them with our own tests.

AI was also used to **draft this README**, which we then reviewed and completed.
