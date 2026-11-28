#include <stdio.h>
#include <stdlib.h>
#include <numa.h>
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
    size_t n = (1UL << 31);
    size_t bytes = n * sizeof(int);

    int *a = malloc(bytes);
    int *b = malloc(bytes);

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

    // prevent compiler optimizing out the loop
    long ck = 0; 
    for (size_t i = 0; i < n; i += 4096) {
        ck += a[i];
    }
    printf("checksum: %ld (expect %ld)\n", ck, 8L * ((n + 4095) / 4096));


    free(a);
    free(b);
}