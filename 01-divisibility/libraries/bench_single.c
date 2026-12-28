// Factorize single large numbers with our own code and with FLINT.
// Usage: bench_single [ours | flint] [n ...]
// Build: gcc -O2 bench_single.c -o /tmp/bench_single -lflint
#include <flint/ulong_extras.h>
#include <string.h>

// Use our prime_factorization directly, with its main function renamed out of the way.
#define main factorization_main
#include "../factorization/benchmark/bench.c"
#undef main

static double now(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec / 1e9;
}

int main(int argc, char **argv) {
    static char *defaults[] = {"100000000000000", "999999999989", "999985999949",
                               "1000000016000000063", "2147483662032385529", "1000000000000000003"};
    int use_flint = argc < 2 || !strcmp(argv[1], "flint");
    char **numbers = argc > 2 ? argv + 2 : defaults;
    int number_count = argc > 2 ? argc - 2 : 6;

    n_factor_t factors;
    n_factor_init(&factors);
    n_factor(&factors, 360, 0);  // the first call can include one-time preparation

    for (int i = 0; i < number_count; i++) {
        num n = strtoull(numbers[i], NULL, 10);
        // Repeat fast calls for at least 0.2 s and report the average time of one call.
        long calls = 0;
        size_t count = 0;
        double start = now(), elapsed;
        do {
            if (use_flint) {
                n_factor_init(&factors);
                n_factor(&factors, n, 0);
                count = factors.num;
            } else {
                free(prime_factorization(n, &count));
            }
            calls++;
        } while ((elapsed = now() - start) < 0.2);
        printf("C, %s: %" PRIu64 ": %.9f s, %zu distinct prime factors\n",
               use_flint ? "flint" : "ours", (uint64_t)n, elapsed / calls, count);
    }
    return 0;
}
