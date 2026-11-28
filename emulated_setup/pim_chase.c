#include <stdio.h>
#include "timer.h"
#include "pim_ops.h"
#include <stdlib.h>
#include <stddef.h>

// tests linked list pointer chasing

struct node {
    int data[4096];
    struct node* next;
};

int main() {
    pim_init();

    size_t n_nodes = 1000000;

    struct node *a = pim_alloc(sizeof(struct node));
    struct node *cur_node = a;

    for (size_t i = 0; i < n_nodes; i++) {
        cur_node->data[0] = i;
        cur_node->next = pim_alloc(sizeof(struct node));
        cur_node = cur_node->next;
    }

    double start = get_time();

    struct node *b = near_chase((void **)a, n_nodes - 1, offsetof(struct node, next));

    double end = get_time();
    double add_time = (end - start);
    printf("time: %f\n", add_time);

    printf("chase: %d\n", b->data[0]);

    cur_node = a;
    for (size_t i = 0; i < n_nodes; i++) {
        struct node *tmp_node = cur_node;
        cur_node = cur_node->next;
        pim_free(tmp_node);
    }
    pim_free(cur_node);

}