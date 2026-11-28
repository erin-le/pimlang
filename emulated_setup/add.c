#include <stdio.h>
#include <stdlib.h>
#include "timer.h"

void add(int *a, const int *b, size_t n) {
    for (size_t i = 0; i < n; i++) {
        a[i] += b[i];
    }
}

void rand_init(int *a, size_t n) {
    for (size_t i = 0; i < n; i++) {
        a[i] = 4;
    }
}

int main() {
    // simple element-wise sum of arrays
    size_t n = (1UL << 31); // 4GB
    size_t bytes = n * sizeof(int);

    int *a = (int *)malloc(bytes);
    int *b = (int *)malloc(bytes);

    if (!a || !b) {
        return EXIT_FAILURE;
    }

    // initialize arrays
    rand_init(a, n);
    rand_init(b, n);

    double start = get_time();

    add(a, b, n);

    double end = get_time();
    double add_time = (double)(end - start);

    printf("Time doing add: %.2f\n", add_time);

    free(a);
    free(b);
}