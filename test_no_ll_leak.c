/* This file is EXPECTED to fail to compile. It proves that a client
   who only includes queue.h has no way to reach ll_push_front, or even
   name ll_status_t - the abuse case from the meeting notes, where
   someone calls LLPushFront(queue) instead of Enqueue(queue) and
   silently breaks queue semantics. Using the undeclared type name
   (not just calling the undeclared function) forces a hard compile
   error rather than a mere implicit-declaration warning. */
#include <stdlib.h>
#include "queue.h"

static int compare_ints(void *a, void *b) { return *(int *)a - *(int *)b; }

int main(void) {
    queue_t *q = queue_create(compare_ints, NULL);

    /* ll_status_t and ll_push_front are declared only in linked_list.h,
       which this file never includes. */
    ll_status_t s = ll_push_front(q, NULL);
    (void)s;

    return 0;
}
