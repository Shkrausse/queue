#include "linked_list.h"
#include "queue.h"
#include "stack.h"
#include <stdio.h>
#include <stdlib.h>


typedef struct node {
    void *data;
    struct node *next;
    struct node *prev;
} node_t;

struct linked_list_t {
    node_t *head;
    node_t *tail;
    size_t length;
    compare_func_t compare;
    print_func_t print;
};

linked_list_t *ll_create(compare_func_t compare, print_func_t print) {
    if (!compare) return NULL;

    linked_list_t *ll = malloc(sizeof(linked_list_t));
    if (!ll) return NULL;
    ll->head = ll->tail = NULL;
    ll->length = 0;
    ll->compare = compare;
    ll->print = print;
    return ll;
}

ll_status_t ll_push_front(linked_list_t *ll, void *data) {
    if (!ll || !data) return LL_ERR_MALLOC;

    node_t *new_node = malloc(sizeof(node_t));
    if (!new_node) return LL_ERR_MALLOC;

    new_node->data = data;
    new_node->prev = NULL;
    new_node->next = ll->head;

    if (ll->head) ll->head->prev = new_node;
    else ll->tail = new_node;

    ll->head = new_node;
    ll->length++;
    return LL_SUCCESS;
}

ll_status_t ll_push_back(linked_list_t *ll, void *data) {
    if (!ll || !data) return LL_ERR_MALLOC;

    node_t *new_node = malloc(sizeof(node_t));
    if (!new_node) return LL_ERR_MALLOC;

    new_node->data = data;
    new_node->next = NULL;
    new_node->prev = ll->tail;

    if (ll->tail) ll->tail->next = new_node;
    else ll->head = new_node;

    ll->tail = new_node;
    ll->length++;
    return LL_SUCCESS;
}

ll_status_t ll_pop_front(linked_list_t *ll, void **out_data) {
    if (!ll || !out_data) return LL_ERR_EMPTY;
    if (!ll->head) return LL_ERR_EMPTY;

    node_t *old_head = ll->head;
    *out_data = old_head->data;
    ll->head = old_head->next;
    if (ll->head) ll->head->prev = NULL;
    else ll->tail = NULL;
    free(old_head);
    ll->length--;
    return LL_SUCCESS;
}

ll_status_t ll_pop_back(linked_list_t *ll, void **out_data) {
    if (!ll || !out_data) return LL_ERR_EMPTY;
    if (!ll->tail) return LL_ERR_EMPTY;

    node_t *old_tail = ll->tail;
    *out_data = old_tail->data;
    ll->tail = old_tail->prev;
    if (ll->tail) ll->tail->next = NULL;
    else ll->head = NULL;
    free(old_tail);
    ll->length--;
    return LL_SUCCESS;
}

void *ll_peek_front(const linked_list_t *ll) {
    if (!ll || !ll->head) return NULL;
    return ll->head->data;
}

size_t ll_length(const linked_list_t *ll) {
    if (!ll) return 0;
    return ll->length;
}

void ll_sort(linked_list_t *ll) {
    if (!ll || !ll->head || !ll->compare) return;

    for (node_t *i = ll->head->next; i != NULL; i = i->next) {
        void *key = i->data;
        node_t *j = i->prev;
        while (j != NULL && ll->compare(j->data, key) > 0) {
            j->next->data = j->data;
            j = j->prev;
        }
        if (j == NULL) ll->head->data = key;
        else j->next->data = key;
    }
}

void ll_print(const linked_list_t *ll, const char *label) {
    if (!ll) return;
    const char *tag = label ? label : "List";

    if (!ll->print) {
        printf("%s: (no print function set)\n", tag);
        return;
    }

    node_t *curr = ll->head;
    printf("%s: ", tag);
    while (curr) {
        if (curr->data) ll->print(curr->data);
        else printf("(null)");
        printf(" -> ");
        curr = curr->next;
    }
    printf("NULL\n");
}

void ll_destroy(linked_list_t *ll, free_func_t free_data) {
    if (!ll) return;
    void *data;
    while (ll_pop_front(ll, &data) == LL_SUCCESS) {
        if (free_data) free_data(data);
    }
    free(ll);
}


static queue_status_t to_queue_status(ll_status_t s) {
    switch (s) {
        case LL_SUCCESS:    return QUEUE_SUCCESS;
        case LL_ERR_MALLOC: return QUEUE_ERR_MALLOC;
        case LL_ERR_EMPTY:  return QUEUE_ERR_EMPTY;
        default:            return QUEUE_ERR_MALLOC;
    }
}

queue_t *queue_create(compare_func_t compare, print_func_t print) {
    return ll_create(compare, print);
}

queue_status_t enqueue(queue_t *q, void *data) {
    return to_queue_status(ll_push_back(q, data));
}

queue_status_t dequeue(queue_t *q, void **out_data) {
    return to_queue_status(ll_pop_front(q, out_data));
}

queue_status_t dequeue_back(queue_t *q, void **out_data) {
    return to_queue_status(ll_pop_back(q, out_data));
}

void *peek(const queue_t *q) {
    return ll_peek_front(q);
}

size_t get_length(const queue_t *q) {
    return ll_length(q);
}

void sort_queue(queue_t *q) {
    ll_sort(q);
}

void print_queue(const queue_t *q) {
    ll_print(q, "Queue");
}

void destroy_queue(queue_t *q, free_func_t free_data) {
    ll_destroy(q, free_data);
}


static stack_status_t to_stack_status(ll_status_t s) {
    switch (s) {
        case LL_SUCCESS:    return STACK_SUCCESS;
        case LL_ERR_MALLOC: return STACK_ERR_MALLOC;
        case LL_ERR_EMPTY:  return STACK_ERR_EMPTY;
        default:            return STACK_ERR_MALLOC;
    }
}

stack_ds_t *stack_create(compare_func_t compare, print_func_t print) {
    return ll_create(compare, print);
}

stack_status_t stack_push(stack_ds_t *s, void *data) {
    return to_stack_status(ll_push_front(s, data));
}

stack_status_t stack_pop(stack_ds_t *s, void **out_data) {
    return to_stack_status(ll_pop_front(s, out_data));
}

void *stack_peek(const stack_ds_t *s) {
    return ll_peek_front(s);
}

size_t stack_length(const stack_ds_t *s) {
    return ll_length(s);
}

void stack_print(const stack_ds_t *s) {
    ll_print(s, "Stack (top -> bottom)");
}

void stack_destroy(stack_ds_t *s, free_func_t free_data) {
    ll_destroy(s, free_data);
}
