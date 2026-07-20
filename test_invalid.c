#include <stdlib.h>
#include "queue.h"

static void print_int(void *data);
static int  compare_ints(void *a, void *b);

int main(void) {
    Queue *q = queue_create(compare_ints, print_int);

    q->head = NULL;

    return 0;
}
