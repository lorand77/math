import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "factorization"))
from factorization import prime_factorization


def divisors(n):
    """Return all positive divisors of the positive integer n, in ascending order."""
    if not isinstance(n, int):
        raise TypeError(f"n must be an integer, got {n!r}")
    if n < 1:
        raise ValueError("n must be a positive integer")
    if n == 1:
        return [1]  # prime_factorization only accepts n > 1

    # Every divisor is a product of the primes of n, each with an exponent from 0 up to its
    # exponent in n. Start with 1 and multiply in all the powers of one prime at a time.
    result = [1]
    for p, exponent in prime_factorization(n).items():
        powers = [p**e for e in range(exponent + 1)]
        result = [d * power for d in result for power in powers]
    return sorted(result)


if __name__ == "__main__":
    n = int(input("Enter value for n: "))
    result = divisors(n)
    print(result)
    print(f"{n} has {len(result)} divisors")
