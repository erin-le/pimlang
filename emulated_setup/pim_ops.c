#include "pim_ops.h"
#include <numa.h>
#include <stdio.h>
#include <stdlib.h>

static void switch_node(int node) {
    if (numa_run_on_node(node) != 0) {
        perror("numa_run_on_node");
        exit(1);
    }
}

void pim_init(void) {
    if (numa_available() < 0) {
        fprintf(stderr, "pim_init: NUMA not available\n");
        exit(1);
    }
    if (numa_max_node() < PIM_NODE) {
        fprintf(stderr, "pim_init: need >= 2 NUMA nodes\n");
        exit(1);
    }
    numa_exit_on_error = 1;
    // Sets mode to "strict"
    numa_set_bind_policy(1);

    // All later page faults (malloc, stack growth) go to the PIM node, with or without run.sh
    struct bitmask *m = numa_allocate_nodemask();
    numa_bitmask_setbit(m, PIM_NODE);
    numa_set_membind(m);
    numa_bitmask_free(m);

    switch_node(HOST_NODE);
}

void *pim_alloc(size_t bytes) {
    return malloc(bytes);
}

void pim_free(void *p) {
    free(p);
}

/* ---------- near_add ---------- */

void near_add_i(int *dst, const int *a, const int *b, size_t n) {
    switch_node(PIM_NODE);

    for (size_t i = 0; i < n; i++) {
        dst[i] = a[i] + b[i];
    }

    switch_node(HOST_NODE);
}

void near_add_f(float *dst, const float *a, const float *b, size_t n) {
    switch_node(PIM_NODE);

    for (size_t i = 0; i < n; i++) {
        dst[i] = a[i] + b[i];
    }

    switch_node(HOST_NODE);
}

/* ---------- near_mul (array * array) ---------- */

void near_mul_i(int *dst, const int *a, const int *b, size_t n) {
    switch_node(PIM_NODE);

    for (size_t i = 0; i < n; i++) {
        dst[i] = a[i] * b[i];
    }

    switch_node(HOST_NODE);
}

void near_mul_f(float *dst, const float *a, const float *b, size_t n) {
    switch_node(PIM_NODE);

    for (size_t i = 0; i < n; i++) {
        dst[i] = a[i] * b[i];
    }

    switch_node(HOST_NODE);
}

/* ---------- near_mul (array * scalar) ---------- */

void near_muls_i(int *dst, const int *a, int s, size_t n) {
    switch_node(PIM_NODE);

    for (size_t i = 0; i < n; i++) {
        dst[i] = a[i] * s;
    }

    switch_node(HOST_NODE);
}

void near_muls_f(float *dst, const float *a, float s, size_t n) {
    switch_node(PIM_NODE);

    for (size_t i = 0; i < n; i++) {
        dst[i] = a[i] * s;
    }

    switch_node(HOST_NODE);
}

/* ---------- near_dot ---------- */

int near_dot_i(const int *a, const int *b, size_t n) {
    switch_node(PIM_NODE);

    int sum = 0;
    for (size_t i = 0; i < n; i++) {
        sum += a[i] * b[i];
    }

    switch_node(HOST_NODE);
    return sum;
}

double near_dot_f(const float *a, const float *b, size_t n) {
    switch_node(PIM_NODE);

    double sum = 0.0;
    for (size_t i = 0; i < n; i++) {
        sum += (double)a[i] * b[i];
    }

    switch_node(HOST_NODE);
    return sum;
}

/* ---------- near_chase ---------- */

// offset = 0 for plain multi-level pointers (***p); offsetof(struct, next) for linked lists
void *near_chase(void *p, size_t n, size_t offset) {
    switch_node(PIM_NODE);

    for (size_t i = 0; i < n; i++) {
        p = *(void **)((char *)p + offset);
    }

    switch_node(HOST_NODE);
    return p;
}