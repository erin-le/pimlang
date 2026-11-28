#include "pim_ops.h"

void *pim_alloc(size_t bytes) { 
    return numa_alloc_onnode(bytes, PIM_NODE);
}

void pim_free(void *a, size_t bytes) {
    numa_free(a, bytes);
}


static void switch_node(int node) {
    if (numa_run_on_node(node) != 0) {
        perror("numa_run_on_node");
        exit(1);
    }
}


void pim_init() {
    if (numa_available() < 0) {
        exit(1);
    }
    numa_exit_on_error = 1;
    // Sets mode to "strict"
    numa_set_bind_policy(1);
    switch_node(HOST_NODE);
}

void near_add(int *a, const int *b, size_t n) {
    switch_node(PIM_NODE);

    for (size_t i = 0; i < n; i++) {
        a[i] += b[i];
    }

    switch_node(HOST_NODE);
}

void near_mul(int *a, const int *b, size_t n) {
    switch_node(PIM_NODE);

    for (size_t i = 0; i < n; i++) {
        a[i] *= b[i];
    }

    switch_node(HOST_NODE);
}

int near_dot(const int *a, const int *b, size_t n) {
    switch_node(PIM_NODE);

    int sum = 0;
    for (size_t i = 0; i < n; i++) {
        sum += a[i] * b[i];
    }

    switch_node(HOST_NODE);
    return sum;
}

void *near_chase(void **a, size_t n, size_t offset) {
    switch_node(PIM_NODE);

    for (size_t i = 0; i < n; i++) {
        a = *(void **)((char *)a + offset);
    }

    switch_node(HOST_NODE);
    return a;
}
