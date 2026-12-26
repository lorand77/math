# Primes benchmark: Python, C and Node.js

Time and memory needed to list all primes up to 100,000,000 with the Sieve of Eratosthenes.

| Version | Time (median of 3) | Range | Peak memory | Speedup over Python (list) |
|---|---|---|---|---|
| Node.js | 1.05 s | 1.03–1.08 s | 283 MB | 6.9× |
| C | 1.10 s | 0.99–1.18 s | 118 MB | 6.6× |
| Python, `bytearray` | 3.67 s | 3.62–3.69 s | 366 MB | 2.0× |
| Python, list | 7.26 s | 7.22–7.45 s | 996 MB | – |

The difference between Node.js and C is within the variation between runs.

## Method

- **Python, list:** [primes.py](../primes.py), with 8 bytes per number in the sieve.
- **Python, `bytearray`:** [primes_bytearray.py](../primes_bytearray.py), with 1 byte per number. It crosses out multiples with a slice instead of an inner loop.
- **C and Node.js:** the same loops as `primes.py`, with 1 byte per number.
- Every version returns the full list of primes. Each ran in its own process, one at a time, on a single core.
- Program startup is not included in the time. Peak memory is for the whole process, including the language runtime.
- All versions find 5,761,455 primes. The C and Node.js lists match `primes.py` exactly for every `N` up to 1,000 and for 10,000,000.

## Python list version at other sizes

| N | Primes | Time (median) | Runs |
|---|---|---|---|
| 1,000,000 | 78,498 | 0.059 s | 20 |
| 10,000,000 | 664,579 | 0.69 s | 10 |
| 100,000,000 | 5,761,455 | 7.26 s | 3 |

## Setup

Measured on 2026-12-25 in a Linux virtual machine on an AMD Ryzen 5 5600G, with Python 3.12.3, Node.js 24.24.0 and GCC 13.3.0 (`-O2`).

## Run it

From this folder; each program accepts a different `N` as its first argument:

```
python3 bench.py
python3 bench.py 100000000 primes_bytearray
node bench.js
gcc -O2 bench.c -o /tmp/bench_c && /tmp/bench_c
```
