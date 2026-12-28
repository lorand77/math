# Primes benchmark: Python, C and Node.js

Time and memory needed to list all primes up to 150,000,000 with the Sieve of Eratosthenes.

| Version | Time (median of 3) | Range | Peak memory | Speedup over Python (list) |
|---|---|---|---|---|
| C | 1.39 s | 1.38–1.53 s | 176 MB | 7.5× |
| Node.js | 1.53 s | 1.50–1.66 s | 407 MB | 6.8× |
| Python, `bytearray` | 5.40 s | 5.29–5.56 s | 519 MB | 1.9× |
| Python, list | 10.42 s | 10.38–10.76 s | 1,480 MB | – |

C and Node.js are close: their ranges overlap slightly.

## Method

- **Python, list:** [primes.py](../primes.py), with 8 bytes per number in the sieve.
- **Python, `bytearray`:** [primes_bytearray.py](../primes_bytearray.py), with 1 byte per number. It crosses out multiples with a slice instead of an inner loop.
- **C and Node.js:** the same loops as `primes.py`, with 1 byte per number.
- Every version returns the full list of primes. Each ran in its own process, one at a time, on a single core.
- Program startup is not included in the time. Peak memory is for the whole process, including the language runtime.
- All versions find 8,444,396 primes, and a checksum over the whole list is the same for all of them. The C and Node.js lists also match `primes.py` exactly for every `N` up to 1,000 and for 10,000,000.
- The limit is 150,000,000 because the Python list version made the 7.7 GB virtual machine start swapping at 200,000,000. No memory was swapped out during the runs in the table.

## Python list version at other sizes

| N | Primes | Time (median) | Runs |
|---|---|---|---|
| 1,000,000 | 78,498 | 0.059 s | 20 |
| 10,000,000 | 664,579 | 0.69 s | 10 |
| 100,000,000 | 5,761,455 | 7.26 s | 3 |
| 150,000,000 | 8,444,396 | 10.42 s | 3 |

## Setup

Measured on 2026-12-28 (the sizes up to 100,000,000 on 2026-12-25) in a Linux virtual machine on an AMD Ryzen 5 5600G, with Python 3.12.3, Node.js 24.24.0 and GCC 13.3.0 (`-O2`).

## Run it

From this folder; each program accepts a different `N` as its first argument:

```
python3 bench.py
python3 bench.py 150000000 primes_bytearray
node bench.js
gcc -O2 bench.c -o /tmp/bench_c && /tmp/bench_c
```
