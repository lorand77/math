# Factorization benchmark: Python, C and Node.js

Time to calculate the prime factorization of every number from 2 to 1,000,000, one number at a time.

| Version | Time (median of 5) | Range | Speedup over Python |
|---|---|---|---|
| C, 32-bit integers | 0.18 s | 0.17–0.18 s | about 30× |
| C, 64-bit integers | 0.20 s | 0.20–0.20 s | about 27× |
| Node.js | 0.27 s | 0.26–0.27 s | about 20× |
| Python | 5.43 s | 5.40–5.52 s | – |

## Method

- All versions use the algorithm in [factorization.py](../factorization.py): divide out 2, then every odd number up to the square root of what is left of `n`. That is about 90 million loop steps in total.
- Every version returns the primes with their exponents: a dict in Python, a `Map` in Node.js and an array of structs in C.
- Each version ran on its own, one at a time, on a single core. Program startup is not included.
- All versions give identical factorizations for every number from 2 to 1,000,000, with 2,853,708 distinct prime factors in total (counted per number).

## Notes

- Python needs about 60 ns per loop step, Node.js about 3 ns and C about 2 ns. These figures include creating the result for each number.
- C checks `p <= n / p` instead of `p * p <= n`, which gives the same result but cannot overflow.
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
