# Divisors via factorization benchmark: Python, C and Node.js

Time to calculate the divisors of every number from 1 to 2,000,000, one number at a time, by first calculating the prime factorization.

| Version | Time (median of 3) | Range | Speedup over Python |
|---|---|---|---|
| C, 32-bit integers | 0.82 s | 0.81–0.82 s | about 24× |
| C, 64-bit integers | 0.87 s | 0.87–0.89 s | about 22× |
| Node.js | 2.59 s | 2.59–2.65 s | about 7.5× |
| Python | 19.32 s | 19.28–19.51 s | – |

See [comparison.md](comparison.md) for a comparison with the direct method.

## Method

- All versions use the algorithm in [divisors_factorization.py](../divisors_factorization.py): factorize `n`, multiply together the powers of its primes in every combination, and sort the result.
- Python and Node.js call the existing [factorization](../../factorization/) code. The C program contains a copy of it that writes to an array provided by the caller.
- Each version ran on its own, one at a time, on a single core. Program startup is not included.
- All versions give the same divisors as [divisors.py](../../divisors/divisors.py) for every number from 1 to 2,000,000 (compared by checksums), with 29,326,296 divisors in total.

## Notes

- Sorting takes more than half of the Node.js time: without it, Node.js needs 1.19 s. The 64-bit C version needs 0.54 s without sorting.
- The 32-bit C version only works for numbers below 2³² (about 4.3 billion).

## Setup

Measured on 2026-12-28 in a Linux virtual machine on an AMD Ryzen 5 5600G, with Python 3.12.3, Node.js 24.24.0 and GCC 13.3.0 (`-O2`).

## Run it

From this folder; each program accepts a different upper limit as an argument:

```
python3 bench.py
node bench.js
gcc -O2 bench.c -o /tmp/bench_c && /tmp/bench_c
gcc -O2 -DUSE_32BIT bench.c -o /tmp/bench_c32 && /tmp/bench_c32
```
