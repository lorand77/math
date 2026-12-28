# Divisors benchmark: Python, C and Node.js

Time to calculate the divisors of every number from 1 to 2,000,000, one number at a time.

| Version | Time (median of 3) | Range | Speedup over Python |
|---|---|---|---|
| C, 32-bit integers | 2.90 s | 2.90–2.91 s | about 19× |
| Node.js | 3.25 s | 3.24–3.29 s | about 17× |
| C, 64-bit integers | 3.35 s | 3.34–3.39 s | about 17× |
| Python | 55.48 s | 55.22–55.52 s | – |

## Method

- All versions use the algorithm in [divisors.py](../divisors.py): try every `d` up to √n and return a sorted list of divisors. That is about 1,885 million loop steps in total.
- Each version ran on its own, on a single core. Program startup is not included.
- All versions give identical divisors for every number from 1 to 2,000,000 (compared by checksums), with 29,326,296 divisors in total.

## Notes

- Python needs about 29 ns per loop step; C and Node.js need less than 2 ns.
- The 32-bit C version only works for numbers below 2³² (about 4.3 billion).

## Setup

Measured on 2026-12-28 in a Linux virtual machine on an AMD Ryzen 5 5600G, with Python 3.12.3, Node.js 24.24.0 and GCC 13.3.0 (`-O2`).

## Run it

From this folder; each program accepts a different upper limit as an argument:

```
python3 bench.py
node bench.js
gcc -O2 bench.c -o /tmp/bench_c -lm && /tmp/bench_c
gcc -O2 -DUSE_32BIT bench.c -o /tmp/bench_c32 -lm && /tmp/bench_c32
```
