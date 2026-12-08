_This project has been created as part of the 42 curriculum by jaukes, kivan-ei._

## Description

push_swap sorts a stack of integers using a limited set of operations
and a second stack, aiming for the fewest possible moves.

By default, the program uses the adaptive strategy, which selects the most
suitable algorithm based on the disorder of the input. A flag can be used to
choose a specific algorithm instead.

The program only works with valid input; in all other cases, it prints
`Error`. Valid input consists of optional flags followed by integers, each
passed as a separate argument (not as a single string).

### Operations

sa, sb, ss, pa, pb, ra, rb, rr, rra, rrb, rrr.

## Instructions

### Compilation

```bash
make        # builds bin/push_swap
make clean  # removes object files
make fclean # removes object files and the executable
make re     # rebuilds everything
```

### Usage

```bash
./bin/push_swap [--algorithm] [--bench] 1 2 3 4 5
```

Examples:

```bash
./bin/push_swap 3 2 5 1 4                    # adaptive (default)
./bin/push_swap --medium 3 2 5 1 4           # chunk sort
./bin/push_swap --bench --complex 3 2 5 1 4  # quick sort with benchmark info
```

### Flags

Algorithm flags (at most one):

| Flag         | Description                                                         |
| ------------ | ------------------------------------------------------------------- |
| `--simple`   | Uses bubble sort                                                    |
| `--medium`   | Uses chunk sort                                                     |
| `--complex`  | Uses quick sort                                                     |
| `--adaptive` | Chooses the most suitable algorithm based on the disorder (default) |

Providing more than one algorithm flag results in `Error`.

Other flags:

| Flag      | Description                                                            |
| --------- | ---------------------------------------------------------------------- |
| `--bench` | Prints benchmark information. Can be combined with any algorithm flag. |

## Resources

### A detailed explanation and justification of the algorithms selected for this project

### Simple: bubble sort, O(n²)

**How it works.** The program repeatedly passes over stack a. In each step
it compares the top two elements: if the top element is larger than the
one below it, they are swapped with `sa`. The stack is then rotated with
`ra`, moving the next pair to the top. One full rotation through the stack
is one pass, and passes are repeated until the stack is sorted.

**Why this algorithm.** Bubble sort is the simplest algorithm to implement
and reason about, and it performs well when the input is already close to
sorted, because few passes and swaps are needed. Its weakness is that the
number of operations grows quadratically, so it is a poor choice for
heavily disordered or large inputs.

### Medium: chunk sort, O(n√n)

**How it works.** First, every value is replaced by its rank (its position
in the sorted order, from 0 to n-1), so the algorithm works with small
consecutive integers. The rank range is divided into chunks of [size, e.g.
about √n]. The program then goes through stack a, rotating until it finds
an element that belongs to the current chunk, and pushes it to stack b
with `pb`. Chunks are handled in order, starting with the chunk of the
smallest ranks. When stack a is empty, the program repeatedly finds the
largest element in stack b, rotates it to the top [using `rb` or `rrb`,
whichever is shorter], and pushes it back to stack a with `pa`. Because
the largest element is always pushed first, stack a ends up sorted.

**Why this algorithm.** Grouping elements by rank before sorting them
reduces how far elements have to travel on average, which makes this
approach much faster than bubble sort on larger inputs, while being easier
to implement and debug than a recursive algorithm.

### Complex: Quick Sort, O(n log n)

Our algorithm is based on QuickSort, which uses a principle called divide and conquer.

**How it works.** We split the numbers into two group based on the pivot – the median of the current group, one containing the numbers smaller than and equal to the pivot and one containing every number strictly greater than the pivot. We then repeat this process on each group until there is only one number left in each group, which is automatically sorted.

Because we only have two stacks, we use pushes and rotations to separate the numbers. Each recursive call keeps track of how many elements it is responsible for, allowing multiple groups to share the same stack.

Because pushing from one stack to another reverses their order we sort stack A in ascending order and B in descending order. This way everything ends up in the correct order when we push the numbers back.

We keep doing this until all numbers are sorted in stack A and stack B is empty.

**Why this algorithm.** Being O(n log n) makes it pretty efficient for large datasets. We chose this algorithm over something like Radix because we didn't want to do what everyone else did.
