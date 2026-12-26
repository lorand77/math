# Divisors benchmark: Python, C and Node.js

Time to calculate the divisors of every number from 1 to 1,000,000, one number at a time.

| Version | Time (median) | Range | Runs | Speedup over Python |
|---|---|---|---|---|
| C, 32-bit integers | 1.05 s | 1.05–1.07 s | 3 | about 18–21× |
| C, 64-bit integers | 1.24 s | 1.22–1.25 s | 3 | about 15–18× |
| Node.js | 1.26 s | 1.24–1.26 s | 3 | about 15–18× |
| Python | 20.5 s | 18.9–22.2 s | 2 | – |

## Method

- All versions use the algorithm in [divisors.py](../divisors.py): try every `d` up to √n and return a sorted list of divisors. That is about 666 million loop steps in total.
- Each version ran on its own, on a single core. Program startup is not included.
- All versions give identical divisors for every number from 1 to 20,000, and the same total of 13,970,034 divisors up to 1,000,000.

## Notes

- Python needs about 30 ns per loop step; C and Node.js need about 2 ns.
- The 32-bit C version only works for numbers below 2³² (about 4.3 billion).

## Setup

Measured on 2026-12-25 in a Linux virtual machine on an AMD Ryzen 5 5600G, with Python 3.12.3, Node.js 24.24.0 and GCC 13.3.0 (`-O2`).

## Run it

From this folder; each program accepts a different upper limit as an argument:

```
python3 bench.py
node bench.js
gcc -O2 bench.c -o /tmp/bench_c -lm && /tmp/bench_c
gcc -O2 -DUSE_32BIT bench.c -o /tmp/bench_c32 -lm && /tmp/bench_c32
```
