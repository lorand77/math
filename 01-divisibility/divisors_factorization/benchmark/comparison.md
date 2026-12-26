# Divisors: direct method or factorization?

Two ways to calculate all the divisors of a number `n`:

- **Direct:** [divisors.py](../../divisors/divisors.py) tries every number up to √n and collects the ones that divide `n`.
- **Factorization:** [divisors_factorization.py](../divisors_factorization.py) calculates the prime factorization first, then combines the powers of the primes.

**In short:** factorization is 2 to 3 times faster for all numbers up to 1,000,000 in Python and C, and about equal in Node.js. For a single large number it ranges from no gain to thousands of times faster, depending on the prime factors.

## All numbers from 1 to 1,000,000

| Version | Direct | Factorization | Speedup |
|---|---|---|---|
| C, 32-bit integers | 1.05 s | 0.35 s | 3.0× |
| C, 64-bit integers | 1.23 s | 0.38 s | 3.2× |
| Node.js | 1.29 s | 1.25 s | none (within the variation between runs) |
| Python | 19.38 s | 8.24 s | 2.4× |

Medians of 3 runs. Both methods were measured in the same session, so the direct times can differ slightly from the [earlier results](../../divisors/benchmark/results.md).

## Smaller ranges, in Python

| Numbers | Direct | Factorization | Speedup |
|---|---|---|---|
| 1 to 1,000 | 0.0015 s | 0.0034 s | 0.45× (slower) |
| 1 to 10,000 | 0.022 s | 0.029 s | 0.78× (slower) |
| 1 to 100,000 | 0.50 s | 0.42 s | 1.2× |

Medians of 7 runs.

## Single large numbers, in Python

| n | Prime factorization | Divisors | Direct | Factorization | Speedup |
|---|---|---|---|---|---|
| 100,000,000,000,000 | 2¹⁴ · 5¹⁴ | 225 | 0.34 s | 0.00005 s | about 6,900× |
| 963,761,198,400 | 2⁶ · 3⁴ · 5² · 7 · 11 · 13 · 17 · 19 · 23 | 6,720 | 0.033 s | 0.0013 s | about 26× |
| 999,999,999,989 | prime | 2 | 0.046 s | 0.046 s | none |
| 999,985,999,949 | 999,983 · 1,000,003 | 4 | 0.039 s | 0.044 s | 0.88× (slower) |

Medians of 7 runs.

## Why

- **The search ends earlier.** The direct method always tries every number up to √n. Factorization divides out each prime it finds, so `n` shrinks and the search stops sooner. It also skips the even numbers after 2. For all numbers up to 1,000,000 that is about 90 million loop steps instead of 666 million.
- **Each step costs more.** There are about 7 times fewer steps, but the total time drops by only 2 to 3 times. Each factorization step does more work, and combining and sorting the divisors takes extra time.
- **Small numbers have little to save.** √n is small, so the extra work costs more than the shorter search saves.
- **Large primes give no gain.** `n` never shrinks, so factorization also has to search up to √n. It tries half as many numbers, but each step takes about twice as long in Python. A product of two large primes behaves almost the same.
- **Node.js spends its time on the lists.** Factorization takes only about 0.3 s of the 1.25 s. Sorting takes more than half, which cancels out the shorter search.

## Which one to use

- **Direct:** for small numbers (up to about 10,000), or when simple code matters most.
- **Factorization:** for larger numbers, and whenever the prime factorization is useful as well.

## Setup

Measured on 2026-12-26 in a Linux virtual machine on an AMD Ryzen 5 5600G, with Python 3.12.3, Node.js 24.24.0 and GCC 13.3.0 (`-O2`). See [results.md](results.md) for the method and how to run the benchmarks.
