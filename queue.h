#ifndef QUEUE_H
#define QUEUE_H

#include <stddef.h>

typedef int  (*CompareFunc)(void *, void *);
typedef void (*PrintFunc)(void *);
typedef void (*FreeFunc)(void *);

typedef struct Queue Queue;
typedef struct Node Node;

typedef enum {
    QUEUE_SUCCESS = 0,
    QUEUE_ERR_MALLOC,
    QUEUE_ERR_EMPTY
} QueueStatus;

QueueStatus enqueue(Queue *q, void *data);
QueueStatus dequeue(Queue *q, void **out_data);

Queue *queue_create(CompareFunc compare, PrintFunc print);

void *peek(const Queue *q);
size_t get_length(const Queue *q);
void print_queue(const Queue *q);
void sort_queue(Queue *q);
void destroy_queue(Queue *q, FreeFunc free_data);

#endif