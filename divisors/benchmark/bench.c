// Same algorithm as ../divisors.py.
// Build: gcc -O2 bench.c -o /tmp/bench_c -lm      (add -DUSE_32BIT for 32-bit integers)
#include <inttypes.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef USE_32BIT
typedef uint32_t num;
#else
typedef uint64_t num;
#endif

// Return a sorted, malloc'ed array of the divisors of n (n >= 1). The caller frees it.
// noinline: keeps the compiler from dropping work whose result the benchmark never reads.
__attribute__((noinline)) num *divisors(num n, size_t *count) {
    num root = (num)sqrt((double)n);
    while (root > n / root) root--;  // correct a possible rounding error

    // Small divisors fill the array from the front, large ones from the back.
    size_t capacity = 2 * (size_t)root;
    num *result = malloc(capacity * sizeof *result);
    if (!result) abort();
    size_t front = 0, back = capacity;
    for (num d = 1; d <= root; d++) {
        if (n % d == 0) {
            result[front++] = d;
            if (d != n / d) result[--back] = n / d;
        }
    }
    memmove(result + front, result + back, (capacity - back) * sizeof *result);
    *count = front + (capacity - back);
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
