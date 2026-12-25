// Same algorithm as ../primes.py. Usage: bench_c [N], with N below 2^32
// Build: gcc -O2 bench.c -o /tmp/bench_c
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <time.h>

// Return a malloc'ed array of the primes up to N. The caller frees it.
uint32_t *primes_up_to(size_t N, size_t *count) {
    *count = 0;
    if (N < 2) return NULL;

    uint8_t *is_prime = malloc(N + 1);  // 1 byte per number
    if (!is_prime) abort();
    memset(is_prime, 1, N + 1);
    is_prime[0] = 0;
    is_prime[1] = 0;

    for (size_t p = 2; p * p <= N; p++) {
        if (is_prime[p]) {
            for (size_t multiple = p * p; multiple <= N; multiple += p) is_prime[multiple] = 0;
        }
    }

    // C arrays don't grow by themselves, so count the primes first.
    size_t total = 0;
    for (size_t i = 0; i <= N; i++) total += is_prime[i];

    uint32_t *primes = malloc(total * sizeof *primes);
    if (!primes) abort();
    for (size_t i = 2; i <= N; i++) {
        if (is_prime[i]) primes[(*count)++] = (uint32_t)i;
    }
    free(is_prime);
    return primes;
}

int main(int argc, char **argv) {
    size_t N = argc > 1 ? strtoull(argv[1], NULL, 10) : 100000000;
    if (N > UINT32_MAX) {
        fprintf(stderr, "N must be below 2^32\n");
        return 1;
    }

    struct timespec start, end;
    size_t count;
    clock_gettime(CLOCK_MONOTONIC, &start);
    uint32_t *primes = primes_up_to(N, &count);
    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    printf("C: %.2f s, %.0f MB, %zu primes\n", elapsed, usage.ru_maxrss / 1024.0, count);
    free(primes);
    return 0;
}
