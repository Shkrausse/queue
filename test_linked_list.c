#include <stdio.h>
#include <stdlib.h>
#include "linked_list.h"

static void print_int(void *data) { printf("%d", *(int *)data); }
static int  compare_ints(void *a, void *b) { return *(int *)a - *(int *)b; }

static int *mkint(int v) {
    int *p = malloc(sizeof(int));
    *p = v;
    return p;
}

int main(void) {
    linked_list_t *ll = ll_create(compare_ints, print_int);

    ll_push_back(ll, mkint(1));
    ll_push_back(ll, mkint(2));
    ll_push_back(ll, mkint(3));
    ll_print(ll, "Queue-style");

    void *data;
    ll_pop_front(ll, &data);
    printf("FIFO pop_front: %d (expect 1)\n", *(int *)data);
    free(data);

    ll_push_front(ll, mkint(99));
    ll_print(ll, "Stack-style");
    ll_pop_front(ll, &data);
    printf("LIFO pop_front: %d (expect 99)\n", *(int *)data);
    free(data);

    ll_pop_back(ll, &data);
    printf("pop_back: %d (expect 3)\n", *(int *)data);
    free(data);

    printf("length: %zu (expect 1)\n", ll_length(ll));

    linked_list_t *ll2 = ll_create(compare_ints, print_int);
    ll_push_back(ll2, mkint(5));
    ll_push_back(ll2, mkint(1));
    ll_push_back(ll2, mkint(3));
    ll_sort(ll2);
    ll_print(ll2, "Sorted");

    printf("push_front NULL list: %d (expect 1=LL_ERR_MALLOC)\n", ll_push_front(NULL, mkint(1)));
    printf("pop_front NULL list:  %d (expect 2=LL_ERR_EMPTY)\n", ll_pop_front(NULL, &data));
    printf("peek_front NULL list: %p (expect (nil))\n", ll_peek_front(NULL));
    printf("length NULL list:     %zu (expect 0)\n", ll_length(NULL));

    ll_destroy(ll, free);
    ll_destroy(ll2, free);
    return 0;
}
