// Same algorithm as ../divisors_factorization.py.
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

// Copied from ../../factorization/benchmark/bench.c, except that the caller provides the array.
// Store the prime factors of n (n >= 1) in ascending order and return how many there are.
static size_t prime_factorization(num n, factor *factors) {
    size_t count = 0;

    num p = 2;
    while (p <= n / p) {  // same as p * p <= n, but cannot overflow
        if (n % p == 0) {
            unsigned exponent = 0;
            while (n % p == 0) {
                exponent++;
                n /= p;
            }
            factors[count++] = (factor){p, exponent};
        }
        p += p == 2 ? 1 : 2;  // after 2, only odd numbers can be prime
    }

    if (n > 1) factors[count++] = (factor){n, 1};
    return count;
}

static int compare(const void *a, const void *b) {
    num x = *(const num *)a, y = *(const num *)b;
    return (x > y) - (x < y);
}

// Return a sorted, malloc'ed array of the divisors of n (n >= 1). The caller frees it.
// noinline: keeps the compiler from dropping work whose result the benchmark never reads.
__attribute__((noinline)) num *divisors(num n, size_t *count) {
    factor factors[MAX_FACTORS];
    size_t factor_count = prime_factorization(n, factors);

    // Each prime can have an exponent from 0 up to its exponent in n.
    size_t total = 1;
    for (size_t i = 0; i < factor_count; i++) total *= factors[i].exponent + 1;
    num *result = malloc(total * sizeof *result);
    if (!result) abort();

    // Start with 1 and multiply in all the powers of one prime at a time.
    result[0] = 1;
    size_t length = 1;
    for (size_t i = 0; i < factor_count; i++) {
        size_t old_length = length;
        num power = 1;
        for (unsigned e = 1; e <= factors[i].exponent; e++) {
            power *= factors[i].prime;
            for (size_t j = 0; j < old_length; j++) result[length++] = result[j] * power;
        }
    }

    qsort(result, length, sizeof *result, compare);
    *count = length;
    return result;
}

int main(int argc, char **argv) {
    num N = argc > 1 ? (num)strtoull(argv[1], NULL, 10) : 1000000;

    uint64_t total = 0;
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (num n = 1; n <= N; n++) {
        size_t count;
        free(divisors(n, &count));
        total += count;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("C (%d-bit): %.2f s, %" PRIu64 " divisors\n", (int)sizeof(num) * 8, elapsed, total);
    return 0;
}
