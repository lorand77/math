import math


def primes_up_to(N):
    """Return all primes from 1 to N (inclusive), using a Sieve of Eratosthenes in a bytearray."""
    if not isinstance(N, int):
        raise TypeError(f"N must be an integer, got {N!r}")
    if N < 2:
        return []

    # is_prime[i] is 1 if i is prime, else 0. A bytearray uses 1 byte per number, a list 8.
    is_prime = bytearray([1]) * (N + 1)
    is_prime[0] = 0
    is_prime[1] = 0

    for p in range(2, math.isqrt(N) + 1):
        if is_prime[p]:
            # Cross out p*p, p*p + p, p*p + 2p, ... in one step. bytes(count) is count zeros.
            count = len(range(p * p, N + 1, p))
            is_prime[p * p :: p] = bytes(count)

    return [i for i in range(N + 1) if is_prime[i]]


if __name__ == "__main__":
    N = int(input("Enter value for N: "))
    primes = primes_up_to(N)
    print(f"There are {len(primes)} primes between 1 and {N}")
    print(f"The last ones are: {primes[-10:]}")
