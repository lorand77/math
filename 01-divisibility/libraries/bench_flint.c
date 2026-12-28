// Usage: bench_flint [primes | factorization | divisors | divisors-exponents] [N]
// Build: gcc -O2 bench_flint.c -o /tmp/bench_flint -lflint
#include <flint/arith.h>
#include <flint/fmpz.h>
#include <flint/fmpz_poly.h>
#include <flint/ulong_extras.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <time.h>

// Return a malloc'ed array of the primes up to N (N < 2^32). FLINT only gives the next prime,
// so the array grows as needed.
uint32_t *primes_up_to(ulong N, size_t *count) {
    size_t capacity = 1024;
    uint32_t *primes = malloc(capacity * sizeof *primes);
    if (!primes) abort();
    *count = 0;

    n_primes_t iterator;
    n_primes_init(iterator);
    for (ulong p = n_primes_next(iterator); p <= N; p = n_primes_next(iterator)) {
        if (*count == capacity) {
            capacity *= 2;
            primes = realloc(primes, capacity * sizeof *primes);
            if (!primes) abort();
        }
        primes[(*count)++] = (uint32_t)p;
    }
    n_primes_clear(iterator);
    return primes;
}

static int compare(const void *a, const void *b) {
    ulong x = *(const ulong *)a, y = *(const ulong *)b;
    return (x > y) - (x < y);
}

// Return a sorted, malloc'ed array of the divisors of n (n >= 1): FLINT's factorization combined
// with the exponent method of ../divisors_factorization/benchmark/bench.c.
ulong *divisors(ulong n, size_t *count) {
    n_factor_t factors;
    n_factor_init(&factors);
    n_factor(&factors, n, 0);

    size_t total = 1;
    for (int i = 0; i < factors.num; i++) total *= factors.exp[i] + 1;
    ulong *result = malloc(total * sizeof *result);
    if (!result) abort();

    result[0] = 1;
    size_t length = 1;
    for (int i = 0; i < factors.num; i++) {
        size_t old_length = length;
        ulong power = 1;
        for (int e = 1; e <= (int)factors.exp[i]; e++) {
            power *= factors.p[i];
            for (size_t j = 0; j < old_length; j++) result[length++] = result[j] * power;
        }
    }
    qsort(result, length, sizeof *result, compare);
    *count = length;
    return result;
}

int main(int argc, char **argv) {
    const char *task = argc > 1 ? argv[1] : "factorization";
    ulong N = argc > 2 ? strtoull(argv[2], NULL, 10) : 0;  // 0: use the default of the task
    const char *unit = "divisors";
    size_t total = 0;

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    if (!strcmp(task, "primes")) {
        unit = "primes";
        free(primes_up_to(N ? N : 150000000, &total));
    } else if (!strcmp(task, "factorization")) {
        unit = "distinct prime factors";
        if (!N) N = 5000000;
        for (ulong n = 2; n <= N; n++) {
            n_factor_t factors;
            n_factor_init(&factors);
            n_factor(&factors, n, 0);  // 0: a proof of primality is not required
            total += factors.num;
        }
    } else if (!strcmp(task, "divisors")) {
        if (!N) N = 2000000;
        fmpz_t number;
        fmpz_poly_t result;  // FLINT stores the divisors as the coefficients of a polynomial
        fmpz_init(number);
        fmpz_poly_init(result);
        for (ulong n = 1; n <= N; n++) {
            fmpz_set_ui(number, n);
            arith_divisors(result, number);
            total += fmpz_poly_length(result);
        }
        fmpz_poly_clear(result);
        fmpz_clear(number);
    } else if (!strcmp(task, "divisors-exponents")) {
        if (!N) N = 2000000;
        for (ulong n = 1; n <= N; n++) {
            size_t count;
            free(divisors(n, &count));
            total += count;
        }
    } else {
        fprintf(stderr, "Unknown task: %s\n", task);
        return 1;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    printf("FLINT, %s: %.3f s, %.1f MB, %zu %s\n", task, elapsed, usage.ru_maxrss / 1024.0, total, unit);
    return 0;
}
