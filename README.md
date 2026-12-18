# C Eratosthenes Sieve

A small C project built around a custom bitset. It contains a Sieve of Eratosthenes and a simple C comment stripper.

This started as a university assignment (FIT VUT, IJC course, 2024).

## What is inside

- `bitset.h` - a bitset library with two builds: macro based and `static inline`
- `eratosthenes.c/.h` - the Sieve of Eratosthenes
- `primes.c` - finds and prints primes below a limit
- `no-comment.c` - removes C comments from a source file
- `error.c/.h` - `warning()` and `error_exit()` helpers

## Programs

### primes

Allocates a bitset for 666,000,000 numbers, runs the sieve and prints the last 10 primes below the limit. The elapsed time is written to `stderr`.

The sieve runs in `O(n log log n)` time and uses `O(n)` memory.

There are two builds of the same program:

- `primes` - uses the macro version of the bitset
- `primes-i` - uses `static inline` functions (`-DUSE_INLINE`)

Example output (the last 10 primes below 666,000,000, printed in ascending order):

```text
665999813
665999821
665999827
665999833
665999869
665999909
665999911
665999921
665999933
665999987
```

### no-comment

Removes `//` and `/* ... */` comments from a C source file and writes the result to `stdout`. String and character literals are kept as they are.

Usage:

```bash
./no-comment file.c
cat file.c | ./no-comment
```

The program uses a small state machine, so it does not remove `//` or `/*` when they appear inside strings or character constants.

## Bitset design

`bitset_t` is just `unsigned long *`. The first element stores the size of the bitset, and the bits are stored in the following elements.

The API:

| Function / macro | Meaning |
|------------------|---------|
| `bitset_create(name, size)` | Create a bitset on the stack |
| `bitset_alloc(&bs, size)` | Allocate a bitset on the heap |
| `bitset_free(bs)` | Free an allocated bitset |
| `bitset_size(bs)` | Return the number of bits |
| `bitset_fill(bs, value)` | Set all bits to 0 or 1 |
| `bitset_setbit(bs, index, value)` | Set one bit |
| `bitset_getbit(bs, index)` | Read one bit |

The same API is available in two forms:

- **macros** - the default build, implemented as preprocessor macros
- **inline** - real `static inline` functions, enabled with `USE_INLINE`

Bounds checks call `error_exit()` when the index is out of range.

## Build and run

Requirements: a C11 compiler, `make`, `libm` and a POSIX shell (the `Makefile` uses `rm` and `zip`).

```bash
make          # build primes, primes-i and no-comment
make run      # build and run both sieve programs
make clean    # remove binaries and object files
```

Run the programs directly:

```bash
./primes
./primes-i
./no-comment src.c
```

The Makefile uses:

```text
-O2 -g -std=c11 -pedantic -Wall -Wextra -fsanitize=address
```

## Repository structure

```
.
├── bitset.h
├── eratosthenes.c
├── eratosthenes.h
├── error.c
├── error.h
├── no-comment.c
├── primes.c
└── Makefile
```

## Author

Tasmassys Danil (xtasmad00), FIT VUT.
