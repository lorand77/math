// List all primes up to N with primesieve, on one core. Usage: bench_primesieve [N]
// Build: gcc -O2 bench_primesieve.c -o /tmp/bench_primesieve -lprimesieve
#include <primesieve.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <time.h>

int main(int argc, char **argv) {
    uint64_t N = argc > 1 ? strtoull(argv[1], NULL, 10) : 150000000;

    struct timespec start, end;
    size_t count;
    clock_gettime(CLOCK_MONOTONIC, &start);
    uint32_t *primes = primesieve_generate_primes(0, N, &count, UINT32_PRIMES);
    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    printf("primesieve: %.3f s, %.0f MB, %zu primes\n", elapsed, usage.ru_maxrss / 1024.0, count);
    primesieve_free(primes);
    return 0;
}
