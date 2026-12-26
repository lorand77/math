// Same algorithm as ../factorization.py.
// Build: gcc -O2 bench.c -o /tmp/bench_c      (add -DUSE_32BIT for 32-bit integers)
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef USE_32BIT
typedef uint32_t num;
#else
typedef uint64_t num;
#endif

typedef struct {
    num prime;
    unsigned exponent;
} factor;

// The product of the first 16 primes is above 2^64, so n has at most 15 distinct prime factors.
#define MAX_FACTORS 15

// Return a malloc'ed array of the prime factors of n (n > 1), in ascending order. The caller frees it.
// noinline: keeps the compiler from dropping work whose result the benchmark never reads.
__attribute__((noinline)) factor *prime_factorization(num n, size_t *count) {
    factor *factors = malloc(MAX_FACTORS * sizeof *factors);
    if (!factors) abort();
    *count = 0;

    num p = 2;
    while (p <= n / p) {  // same as p * p <= n, but cannot overflow
        if (n % p == 0) {
            unsigned exponent = 0;
            while (n % p == 0) {
                exponent++;
                n /= p;
            }
            factors[(*count)++] = (factor){p, exponent};
        }
        p += p == 2 ? 1 : 2;  // after 2, only odd numbers can be prime
    }

    if (n > 1) factors[(*count)++] = (factor){n, 1};
    return factors;
}

int main(int argc, char **argv) {
    num N = argc > 1 ? (num)strtoull(argv[1], NULL, 10) : 1000000;

    uint64_t total = 0;
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (num n = 2; n <= N; n++) {
        size_t count;
        free(prime_factorization(n, &count));
        total += count;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("C (%d-bit): %.2f s, %" PRIu64 " distinct prime factors\n", (int)sizeof(num) * 8, elapsed, total);
    return 0;
}
