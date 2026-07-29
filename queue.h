#ifndef QUEUE_H
#define QUEUE_H

#include <stddef.h>
#include "common.h"



typedef struct linked_list_t queue_t;

typedef enum {
    QUEUE_SUCCESS = 0,
    QUEUE_ERR_MALLOC,
    QUEUE_ERR_EMPTY
} queue_status_t;

queue_t      *queue_create(compare_func_t compare, print_func_t print);
queue_status_t enqueue(queue_t *q, void *data);
queue_status_t dequeue(queue_t *q, void **out_data);
queue_status_t dequeue_back(queue_t *q, void **out_data);
void       *peek(const queue_t *q);
size_t      get_length(const queue_t *q);
void        sort_queue(queue_t *q);
void        print_queue(const queue_t *q);
void        destroy_queue(queue_t *q, free_func_t free_data);

#endif
