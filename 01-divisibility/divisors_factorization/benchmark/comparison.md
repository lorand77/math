# Divisors: direct method or factorization?

Two ways to calculate all the divisors of a number `n`:

- **Direct:** [divisors.py](../../divisors/divisors.py) tries every number up to √n and collects the ones that divide `n`.
- **Factorization:** [divisors_factorization.py](../divisors_factorization.py) calculates the prime factorization first, then combines the powers of the primes.

**In short:** for all numbers up to 2,000,000, factorization is about 3 to 4 times faster in Python and C, and 1.25 times faster in Node.js. For a single large number it ranges from no gain to thousands of times faster, depending on the prime factors.

## All numbers from 1 to 2,000,000

| Version | Direct | Factorization | Speedup |
|---|---|---|---|
| C, 32-bit integers | 2.90 s | 0.82 s | 3.5× |
| C, 64-bit integers | 3.35 s | 0.87 s | 3.9× |
| Node.js | 3.25 s | 2.59 s | 1.25× |
| Python | 55.48 s | 19.32 s | 2.9× |

Medians of 3 runs, with both methods measured in the same session. Details: [direct](../../divisors/benchmark/results.md), [factorization](results.md).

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

- **The search ends earlier.** The direct method always tries every number up to √n. Factorization divides out each prime it finds, so `n` shrinks and the search stops sooner. It also skips the even numbers after 2. For all numbers up to 2,000,000 that is about 242 million loop steps instead of 1,885 million.
- **Each step costs more.** There are about 8 times fewer steps, but in Python and C the time drops by only 3 to 4 times. Each factorization step does more work, and combining and sorting the divisors takes extra time.
- **Small numbers have little to save.** √n is small, so the extra work costs more than the shorter search saves.
- **Large primes give no gain.** `n` never shrinks, so factorization also has to search up to √n. It tries half as many numbers, but each step takes about twice as long in Python. A product of two large primes behaves almost the same.
- **Node.js spends its time on the lists.** Factorization takes only about 0.6 s of the 2.59 s. Sorting takes more than half, which cancels out most of the gain from the shorter search.

## Which one to use

- **Direct:** for small numbers (up to about 10,000), or when simple code matters most.
- **Factorization:** for larger numbers, and whenever the prime factorization is useful as well.

## Setup

Measured on 2026-12-28 (smaller ranges and single numbers on 2026-12-26) in a Linux virtual machine on an AMD Ryzen 5 5600G, with Python 3.12.3, Node.js 24.24.0 and GCC 13.3.0 (`-O2`). See [results.md](results.md) for the method and how to run the benchmarks.
