def prime_factorization(n):
    """Return the prime factorization of the integer n > 1 as a dict {prime: exponent}."""
    if not isinstance(n, int):
        raise TypeError(f"n must be an integer, got {n!r}")
    if n < 2:
        raise ValueError("n must be greater than 1")

    factors = {}
    p = 2
    # n shrinks as factors are divided out. Once p * p > n, what is left of n is 1 or a prime.
    while p * p <= n:
        # Only primes can divide n here: smaller factors were already divided out.
        while n % p == 0:
            factors[p] = factors.get(p, 0) + 1
            n //= p
        p += 1 if p == 2 else 2  # after 2, only odd numbers can be prime

    if n > 1:
        factors[n] = 1
    return factors


def format_factorization(factors):
    """Return the factorization as text, for example '2^3 * 3^2 * 5'."""
    return " * ".join(f"{p}^{e}" if e > 1 else str(p) for p, e in factors.items())


if __name__ == "__main__":
    n = int(input("Enter value for n: "))
    print(f"{n} = {format_factorization(prime_factorization(n))}")
