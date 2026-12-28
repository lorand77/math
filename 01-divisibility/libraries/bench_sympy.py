# Usage: python3 bench_sympy.py [sieve | primerange | factorization | divisors] [N]
import resource
import sys
import time

from sympy import divisors, factorint, primerange, sieve


def total_factors(N):
    return sum(len(factorint(n)) for n in range(2, N + 1))


def total_divisors(N):
    return sum(len(divisors(n)) for n in range(1, N + 1))


# The upper limits of the ranges are exclusive in SymPy, so N + 1 includes N.
TASKS = {
    "sieve": (100_000_000, lambda N: len(list(sieve.primerange(N + 1))), "primes"),
    "primerange": (10_000_000, lambda N: len(list(primerange(N + 1))), "primes"),
    "factorization": (5_000_000, total_factors, "distinct prime factors"),
    "divisors": (2_000_000, total_divisors, "divisors"),
}

task = sys.argv[1] if len(sys.argv) > 1 else "factorization"
default_N, function, unit = TASKS[task]
N = int(sys.argv[2]) if len(sys.argv) > 2 else default_N

start = time.perf_counter()
total = function(N)
elapsed = time.perf_counter() - start

memory = resource.getrusage(resource.RUSAGE_SELF).ru_maxrss / 1024
print(f"SymPy, {task}: {elapsed:.2f} s, {memory:.0f} MB, {total} {unit}")
