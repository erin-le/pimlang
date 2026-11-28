#ifndef PIM_OPS_H
#define PIM_OPS_H

#include <numa.h>
#include <stdio.h>

#define HOST_NODE 0
#define PIM_NODE 1

void pim_init(void);
void *pim_alloc(size_t bytes);
void  pim_free(void *p);

void near_add_i(int *dst, const int *a, const int *b, size_t n);
void near_add_f(float *dst, const float *a, const float *b, size_t n);

void near_mul_i(int *dst, const int *a, const int *b, size_t n);
void near_mul_f(float *dst, const float *a, const float *b, size_t n);

void near_muls_i(int *dst, const int *a, int s, size_t n);
void near_muls_f(float *dst, const float *a, float s, size_t n);

int near_dot_i(const int *a, const int *b, size_t n);
double near_dot_f(const float *a, const float *b, size_t n);

void *near_chase(void *p, size_t n, size_t offset);

#endif