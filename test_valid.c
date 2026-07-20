#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

static void print_int(void *data) { printf("%d", *(int *)data); }
static int  compare_ints(void *a, void *b) { return *(int *)a - *(int *)b; }

int main(void) {
    Queue *q = queue_create(compare_ints, print_int);

    int *ptr = malloc(sizeof(int));
    *ptr = 10;
    enqueue(q, ptr);

    print_queue(q);

    destroy_queue(q, free);
    return 0;
}
