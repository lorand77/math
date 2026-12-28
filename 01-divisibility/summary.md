# Divisibility benchmarks: summary

Results of all the benchmarks in this folder, in Python, C and Node.js.

## Times

| Task | Python | Node.js | C, 64-bit | C, 32-bit |
|---|---|---|---|---|
| [Primes](primes/benchmark/results.md) up to 150,000,000 | 10.42 s | 1.53 s | 1.39 s ¹ | – |
| [Factorization](factorization/benchmark/results.md) of every number from 2 to 5,000,000 | 53.45 s | 2.12 s | 1.75 s | 1.53 s |
| [Divisors, direct](divisors/benchmark/results.md), every number from 1 to 2,000,000 | 55.48 s | 3.25 s | 3.35 s | 2.90 s |
| [Divisors via factorization](divisors_factorization/benchmark/results.md), every number from 1 to 2,000,000 | 19.32 s | 2.59 s | 0.87 s | 0.82 s |

¹ The primes benchmark has a single C version, not separate 64-bit and 32-bit ones.

## Speedup over Python

| Task | Node.js | C, 64-bit | C, 32-bit |
|---|---|---|---|
| Primes | 6.8× | 7.5× | – |
| Factorization | 25× | 31× | 35× |
| Divisors, direct | 17× | 17× | 19× |
| Divisors via factorization | 7.5× | 22× | 24× |

## Peak memory

| Task | Python | Node.js | C |
|---|---|---|---|
| Primes up to 150,000,000 | 1,480 MB (`bytearray`: 519 MB) | 407 MB | 176 MB |
| Factorization of every number from 2 to 5,000,000 | 12 MB | 55 MB | 1.5 MB |
| Divisors, direct, every number from 1 to 2,000,000 | 12 MB | 55 MB | 2 MB |
| Divisors via factorization, every number from 1 to 2,000,000 | 12 MB | 59 MB | 1.5 MB |
| *For comparison: an empty program* | 10 MB | 43 MB | 1.2 MB |

Memory is for the whole process, including the language runtime. The 64-bit and 32-bit C versions use about the same.

## A better algorithm or data structure

| Change | Python | Node.js | C, 64-bit | C, 32-bit |
|---|---|---|---|---|
| Divisors: factorization instead of the direct method ([comparison](divisors_factorization/benchmark/comparison.md)) | 2.9× | 1.25× | 3.9× | 3.5× |
| Primes: `bytearray` with slices instead of a list | 1.9× (5.40 s) | – | – | – |

The `bytearray` also reduces peak memory to about a third.

## Compared with libraries

| Task | Fastest library | Compared with our code in the same language |
|---|---|---|
| Primes up to 150,000,000 | primesieve (C) | 40× faster |
| Factorization up to 5,000,000 | FLINT (C) | 1.3× slower |
| Divisors up to 2,000,000 | FLINT (C) | 1.2× slower |
| Factorization of a 19-digit number with two large primes | FLINT (C) | about 8,000× faster |

See [our code compared with SymPy, primesieve and FLINT](libraries/results.md) for all the results, including Python.

## Conclusions

- **C and Node.js are about 7 to 35 times faster than Python** with the same algorithm.
- **Node.js is close to C in simple number loops:** about 10% slower for primes, about equal to 64-bit C for direct divisors, and 1.2 to 1.4 times slower for factorization.
- **Node.js falls behind when it handles many small lists.** For divisors via factorization it is about 3 times slower than C, because sorting the lists takes over half of its time.
- **32-bit integers make C about 6 to 13% faster** than 64-bit ones, but only work for numbers below 2³² (about 4.3 billion).
- **Only the primes need much memory,** because the sieve and the list of primes are kept in memory as a whole. The other benchmarks handle one number at a time and discard each result, so most of their memory is the language runtime itself.
- **Factorization is the better way to find divisors of large numbers,** unless they have large prime factors. For small numbers (up to about 10,000) the direct method is faster in Python.
- **Libraries pay off for listing primes and for large numbers.** For many small numbers our simple code is just as fast.

## Setup

Measured on 2026-12-28 in a Linux virtual machine on an AMD Ryzen 5 5600G, with Python 3.12.3, Node.js 24.24.0 and GCC 13.3.0 (`-O2`). Times are medians of 3 runs, on a single core, without program startup. Peak memory is also the median of 3 runs.
