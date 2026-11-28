#include <stdio.h>
#include "timer.h"
#include "pim_ops.h"
#include <stdlib.h>

void rand_init(int *a, size_t n) {
    for (size_t i = 0; i < n; i++) {
        a[i] = 4;
    }
}

int main() {
    pim_init();

    // simple element-wise sum of arrays
    size_t n = (1UL << 31); // 4GB
    size_t bytes = n * sizeof(int);

    int *a = pim_alloc(bytes);
    int *b = pim_alloc(bytes);

    if (!a || !b) {
        return EXIT_FAILURE;
    }

    // initialize arrays
    rand_init(a, n);
    rand_init(b, n);

    double start = get_time();

    near_add(a, b, n);

    double end = get_time();
    double add_time = (end - start);

    printf("Time doing add: %.2f\n", add_time);

    pim_free(a, bytes);
    pim_free(b, bytes);
}