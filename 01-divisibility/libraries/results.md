# Our code compared with SymPy, primesieve and FLINT

How our programs compare with common libraries: [SymPy](https://www.sympy.org) in Python, and [primesieve](https://github.com/kimwalisch/primesieve) and [FLINT](https://flintlib.org) in C.

**In short:** for many small numbers our simple code keeps up with the libraries, and is often a little faster. For listing primes, primesieve is about 40 times faster than our C version. For single large numbers the libraries can be thousands of times faster.

## C: many numbers

| Task | Version | Time (median of 5) | Range | Compared with ours |
|---|---|---|---|---|
| Primes up to 150,000,000 | primesieve | 0.038 s | 0.035–0.054 s | 40× faster |
| | FLINT | 0.20 s | 0.19–0.21 s | 7.5× faster |
| | **Ours** | 1.51 s | 1.47–1.53 s | – |
| Factorization, 2 to 5,000,000 | **Ours** | 1.78 s | 1.75–1.82 s | – |
| | FLINT `n_factor` | 2.29 s | 2.24–2.38 s | 1.3× slower |
| Divisors, 1 to 2,000,000 | **Ours**, via factorization | 0.89 s | 0.87–0.92 s | – |
| | FLINT `n_factor` with our exponent method | 1.08 s | 1.07–1.10 s | 1.2× slower |
| | FLINT `arith_divisors` | 1.49 s | 1.45–1.50 s | 1.7× slower |

Our C versions use 64-bit integers here (32-bit for the list of primes) and were measured again in the same session.

## Python: many numbers

| Task | Version | Time (median) | Compared with ours |
|---|---|---|---|
| Primes up to 10,000,000 | **Ours** (list) | 0.69 s | – |
| | SymPy `primerange` | 5.97 s | 8.7× slower |
| Primes up to 100,000,000 | **Ours** (list) | 7.26 s | – |
| | SymPy `sieve` | 15.6 s | 2.1× slower |
| Factorization, 2 to 5,000,000 | **Ours** | 53.45 s | – |
| | SymPy `factorint` | 58.28 s | 1.1× slower |
| Divisors, 1 to 2,000,000 | **Ours**, via factorization | 19.32 s | – |
| | SymPy `divisors` | 22.60 s | 1.2× slower |
| | **Ours**, direct | 55.48 s | 2.9× slower |

SymPy: medians of 3 runs (`sieve`: 4). Our times come from the existing benchmarks: [primes](../primes/benchmark/results.md), [factorization](../factorization/benchmark/results.md), [divisors direct](../divisors/benchmark/results.md) and [via factorization](../divisors_factorization/benchmark/results.md).

## Factorizing a single large number

| n | Prime factors | Python, ours | SymPy | C, ours | FLINT |
|---|---|---|---|---|---|
| 100,000,000,000,000 | 2¹⁴ · 5¹⁴ | 0.0028 ms | 0.055 ms | 0.00016 ms | 0.00011 ms |
| 999,999,999,989 | prime | 37 ms | 0.12 ms | 0.88 ms | 0.017 ms |
| 999,985,999,949 | 999,983 · 1,000,003 | 37 ms | 0.12 ms | 0.88 ms | 0.016 ms |
| 1,000,000,016,000,000,063 | 1,000,000,007 · 1,000,000,009 | 39.7 s | 0.25 ms | 0.89 s | 0.36 ms |
| 2,147,483,662,032,385,529 | 1,000,000,007 · 2,147,483,647 | 40.1 s | 0.82 ms | 0.88 s | 0.10 ms |
| 1,000,000,000,000,000,003 | prime | 38.9 s | 0.16 ms | 0.88 s | 0.017 ms |

Medians of 3 runs (1 ms = 0.001 s). The three Python runs of about 40 s were done once each, side by side.

## Peak memory

| Task | Ours, Python | SymPy | Ours, C | primesieve | FLINT |
|---|---|---|---|---|---|
| Primes up to 150,000,000 | 1,480 MB | – | 176 MB | 37 MB | 35 MB |
| Primes up to 100,000,000 | 996 MB | 1,073 MB (`sieve`) | – | – | – |
| Factorization and divisors | 12 MB | 45 MB | 2 MB | – | 7–8 MB |

## Why

- **Primes:** primesieve and FLINT sieve in small blocks that fit in the CPU cache, instead of one large array. They only need memory for one block and the list of primes.
- **Many small numbers:** trial division needs few steps here, so there is little for a cleverer method to save. The libraries are built for much larger numbers too and choose between several methods, and that extra work probably makes them a little slower.
- **Large numbers:** trial division has to try every odd number up to the second-largest prime factor or the square root. The libraries first test whether the number is prime, which takes well under a millisecond, and find large factors with better methods such as Pollard's rho.
- **SymPy `primerange`:** it looks for one prime after another and tests each candidate, which is slow for a whole range. It uses little memory, though. `sieve` is the faster choice in SymPy.
- **1,000,000,016,000,000,063 is a special case:** its two primes are almost equal, and there is a simple method (Fermat's) that finds such factors almost immediately. That is why there is a second number of similar size with primes further apart.

## Which one to use

- **Listing primes:** primesieve.
- **Factorizing numbers above about 12 digits:** SymPy or FLINT, unless you know that the prime factors are small.
- **Many numbers up to a few million:** our code is just as good.

## Method

- All libraries give exactly the same results as our C code (compared by checksums): primes up to 150,000,000, factorizations up to 5,000,000 and divisors up to 2,000,000. SymPy's prime lists were only compared by the number of primes.
- Each version ran on its own, one at a time, on a single core. Program startup and importing SymPy are not included.
- SymPy's `sieve` was limited to 100,000,000 because of its memory use, and `primerange` to 10,000,000 because of its speed. No memory was swapped out during the runs.
- SymPy used Python's own integers. It can be faster on large numbers with the optional package `gmpy2`, which was not installed.

## Setup

Measured on 2026-12-28 in a Linux virtual machine on an AMD Ryzen 5 5600G, with Python 3.12.3, SymPy 1.12, primesieve 12.0, FLINT 3.0.1 and GCC 13.3.0 (`-O2`). Our primes up to 10,000,000 and 100,000,000 in Python were measured on 2026-12-25.

## Run it

Install the libraries on Ubuntu:

```
sudo apt install python3-sympy libprimesieve-dev libflint-dev
```

From this folder; the first three programs accept a different upper limit as their last argument:

```
python3 bench_sympy.py sieve            # or: primerange, factorization, divisors
gcc -O2 bench_primesieve.c -o /tmp/bench_primesieve -lprimesieve && /tmp/bench_primesieve
gcc -O2 bench_flint.c -o /tmp/bench_flint -lflint
/tmp/bench_flint primes                 # or: factorization, divisors, divisors-exponents
python3 bench_single.py sympy           # or: ours (takes about 2 minutes)
gcc -O2 bench_single.c -o /tmp/bench_single -lflint && /tmp/bench_single flint    # or: ours
```
