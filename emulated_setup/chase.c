#include <stdio.h>
#include "timer.h"
#include <stdlib.h>

// tests linked list pointer chasing

void *chase(void **a, size_t n, size_t offset) {
    for (size_t i = 0; i < n; i++) {
        a = *(void **)((char *)a + offset);
    }
    return a;
}

struct node {
    int data[4096];
    struct node* next;
};

int main() {
    size_t n_nodes = 1000000;

    struct node *a = malloc(sizeof(struct node));
    struct node *cur_node = a;

    for (size_t i = 0; i < n_nodes; i++) {
        cur_node->data[0] = i;
        cur_node->next = malloc(sizeof(struct node));
        cur_node = cur_node->next;
    }

    double start = get_time();

    struct node *b = chase((void **)a, n_nodes - 1, 4096 * sizeof(int));

    double end = get_time();
    double add_time = (end - start);
    printf("time: %f\n", add_time);

    printf("chase: %d\n", b->data[0]);

    cur_node = a;
    for (size_t i = 0; i < n_nodes; i++) {
        struct node *tmp_node = cur_node;
        cur_node = cur_node->next;
        free(tmp_node);
    }

}