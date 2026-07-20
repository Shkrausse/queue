#include "queue.h"
#include <stdio.h>
#include <stdlib.h>



typedef struct Node {
    void *data;
    struct Node *next;
    struct Node *prev;
} Node;

struct Queue {
    Node *head;
    Node *tail;
    size_t length;
    CompareFunc compare;
    PrintFunc print;
};



QueueStatus enqueue(Queue *q, void *data) {
    if (!q || !data) return QUEUE_ERR_MALLOC;

    Node *new_node = malloc(sizeof(Node));
    if (!new_node) return QUEUE_ERR_MALLOC;

    new_node->data = data;
    new_node->next = NULL;
    new_node->prev = q->tail;

    if (q->tail) q->tail->next = new_node;
    else q->head = new_node;

    q->tail = new_node;
    q->length++;
    return QUEUE_SUCCESS;
}

QueueStatus dequeue(Queue *q, void **out_data) {
    if (!q || !out_data) return QUEUE_ERR_EMPTY;
    if (!q->head) return QUEUE_ERR_EMPTY;
    Node *old_head = q->head;
    *out_data = old_head->data;
    q->head = old_head->next;
    if (q->head) q->head->prev = NULL;
    else q->tail = NULL;
    free(old_head);
    q->length--;
    return QUEUE_SUCCESS;
}

QueueStatus dequeue_back(Queue *q, void **out_data) {
    if (!q || !out_data) return QUEUE_ERR_EMPTY;
    if (!q->tail) return QUEUE_ERR_EMPTY;
    Node *old_tail = q->tail;
    *out_data = old_tail->data;
    q->tail = old_tail->prev;
    if (q->tail) q->tail->next = NULL;
    else q->head = NULL;
    free(old_tail);
    q->length--;
    return QUEUE_SUCCESS;
}

void *peek(const Queue *q) {
    if (!q || !q->head) return NULL;
    return q->head->data;
}

size_t get_length(const Queue *q) {
    if (!q) return 0;
    return q->length;
}

void sort_queue(Queue *q) {
    if (!q || !q->head || !q->compare) return;
    for (Node *i = q->head->next; i != NULL; i = i->next) {
        void *key = i->data;
        Node *j = i->prev;
        while (j != NULL && q->compare(j->data, key) > 0) {
            j->next->data = j->data;
            j = j->prev;
        }
        if (j == NULL) q->head->data = key;
        else j->next->data = key;
    }
}

void print_queue(const Queue *q) {
    if (!q) return;
    if (!q->print) {
        printf("Queue: (no print function set)\n");
        return;
    }
    Node *curr = q->head;
    printf("Queue: ");
    while (curr) {
        if (curr->data) q->print(curr->data);
        else printf("(null)");
        printf(" -> ");
        curr = curr->next;
    }
    printf("NULL\n");
}

Queue *queue_create(CompareFunc compare, PrintFunc print) {
    if (!compare) return NULL; 

    Queue *q = malloc(sizeof(Queue));
    if (!q) return NULL;
    q->head = q->tail = NULL;
    q->length = 0;
    q->compare = compare;
    q->print = print;
    return q;
}

void destroy_queue(Queue *q, FreeFunc free_data) {
    if (!q) return;
    void *data;
    while (dequeue(q, &data) == QUEUE_SUCCESS) {
        if (free_data) free_data(data);
    }
    free(q);
}