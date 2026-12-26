import math


def primes_up_to(N):
    """Return all primes from 1 to N (inclusive), using the Sieve of Eratosthenes."""
    if not isinstance(N, int):
        raise TypeError(f"N must be an integer, got {N!r}")
    if N < 2:
        return []

    # is_prime[i] tells whether i is prime. Start with all True, then cross out multiples.
    is_prime = [True] * (N + 1)
    is_prime[0] = False
    is_prime[1] = False

    for p in range(2, math.isqrt(N) + 1):
        if is_prime[p]:
            # Smaller multiples of p were already crossed out by smaller primes.
            for multiple in range(p * p, N + 1, p):
                is_prime[multiple] = False

    return [i for i in range(N + 1) if is_prime[i]]


if __name__ == "__main__":
    N = int(input("Enter value for N: "))
    primes = primes_up_to(N)
    print(f"There are {len(primes)} primes between 1 and {N}")
    print(f"The last ones are: {primes[-10:]}")
