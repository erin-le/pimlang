#ifndef PIM_OPS_H
#define PIM_OPS_H

#include <numa.h>
#include <stdio.h>

#define HOST_NODE 0
#define PIM_NODE 1

void pim_init();
void *pim_alloc(size_t bytes);
void pim_free(void *a, size_t bytes);

void near_add(int *a, const int *b, size_t n);
void near_mul(int *a, const int *b, size_t n);
int near_dot(const int *a, const int *b, size_t n);
void *near_chase(void **a, size_t n, size_t offset);

#endif