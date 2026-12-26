# Divisors via factorization benchmark: Python, C and Node.js

Time to calculate the divisors of every number from 1 to 1,000,000, one number at a time, by first calculating the prime factorization.

| Version | Time (median of 3) | Range | Speedup over Python |
|---|---|---|---|
| C, 32-bit integers | 0.35 s | 0.35–0.37 s | about 24× |
| C, 64-bit integers | 0.38 s | 0.38–0.39 s | about 22× |
| Node.js | 1.25 s | 1.24–1.35 s | about 6.6× |
| Python | 8.24 s | 8.09–8.39 s | – |

See [comparison.md](comparison.md) for a comparison with the direct method.

## Method

- All versions use the algorithm in [divisors_factorization.py](../divisors_factorization.py): factorize `n`, multiply together the powers of its primes in every combination, and sort the result.
- Python and Node.js call the existing [factorization](../../factorization/) code. The C program contains a copy of it that writes to an array provided by the caller.
- Each version ran on its own, one at a time, on a single core. Program startup is not included.
- All versions give the same divisors as [divisors.py](../../divisors/divisors.py) for every number from 1 to 1,000,000, with 13,970,034 divisors in total. Python was compared list by list, C and Node.js by a checksum over all the lists.

## Notes

- Sorting takes more than half of the Node.js time: without it, Node.js needs 0.59 s. The 64-bit C version needs 0.23 s without sorting.
- The 32-bit C version only works for numbers below 2³² (about 4.3 billion).

## Setup

Measured on 2026-12-26 in a Linux virtual machine on an AMD Ryzen 5 5600G, with Python 3.12.3, Node.js 24.24.0 and GCC 13.3.0 (`-O2`).

## Run it

From this folder; each program accepts a different upper limit as an argument:

```
python3 bench.py
node bench.js
gcc -O2 bench.c -o /tmp/bench_c && /tmp/bench_c
gcc -O2 -DUSE_32BIT bench.c -o /tmp/bench_c32 && /tmp/bench_c32
```
