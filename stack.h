#ifndef STACK_H
#define STACK_H

#include <stddef.h>
#include "common.h"



typedef struct linked_list_t stack_ds_t;

typedef enum {
    STACK_SUCCESS = 0,
    STACK_ERR_MALLOC,
    STACK_ERR_EMPTY
} stack_status_t;

stack_ds_t     *stack_create(compare_func_t compare, print_func_t print);
stack_status_t stack_push(stack_ds_t *s, void *data);
stack_status_t stack_pop(stack_ds_t *s, void **out_data);
void       *stack_peek(const stack_ds_t *s);
size_t      stack_length(const stack_ds_t *s);
void        stack_print(const stack_ds_t *s);
void        stack_destroy(stack_ds_t *s, free_func_t free_data);

#endif

