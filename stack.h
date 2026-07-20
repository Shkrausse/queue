#ifndef STACK_H
#define STACK_H

#include <stddef.h>

typedef int  (*CompareFunc)(void *, void *);
typedef void (*PrintFunc)(void *);
typedef void (*FreeFunc)(void *);

typedef struct Stack Stack;

typedef enum {
    STACK_SUCCESS = 0,
    STACK_ERR_MALLOC,
    STACK_ERR_EMPTY
} StackStatus;

Stack      *stack_create(CompareFunc compare, PrintFunc print);
StackStatus stack_push(Stack *s, void *data);
StackStatus stack_pop(Stack *s, void **out_data);
void       *stack_peek(const Stack *s);
size_t      stack_length(const Stack *s);
void        stack_print(const Stack *s);
void        stack_destroy(Stack *s, FreeFunc free_data);

#endif
