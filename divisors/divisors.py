import math


def divisors(n):
    """Return all positive divisors of the positive integer n, in ascending order."""
    if not isinstance(n, int):
        raise TypeError(f"n must be an integer, got {n!r}")
    if n < 1:
        raise ValueError("n must be a positive integer")

    small = []
    large = []
    # Divisors come in pairs (d, n // d), so checking up to sqrt(n) finds them all.
    for d in range(1, math.isqrt(n) + 1):
        if n % d == 0:
            small.append(d)
            if d != n // d:  # don't add the root of a perfect square twice
                large.append(n // d)
    return small + large[::-1]


if __name__ == "__main__":
    n = int(input("Enter value for n: "))
    result = divisors(n)
    print(result)
    print(f"{n} has {len(result)} divisors")
