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
    size_t n = (1UL << 31);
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

    near_add_i(a, a, b, n);

    double end = get_time();
    double add_time = (end - start);

    printf("Time doing add: %.2f\n", add_time);

    // prevent compiler optimizing out the loop
    long ck = 0; 
    for (size_t i = 0; i < n; i += 4096) {
        ck += a[i];
    }
    printf("checksum: %ld (expect %ld)\n", ck, 8L * ((n + 4095) / 4096));

    pim_free(a);
    pim_free(b);
}