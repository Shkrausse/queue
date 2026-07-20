#include "stack.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct SNode {
    void *data;
    struct SNode *next;
} SNode;


struct Stack {
    SNode *top;
    size_t length;
    CompareFunc compare;
    PrintFunc print;
};

Stack *stack_create(CompareFunc compare, PrintFunc print) {
    if (!compare) return NULL;

    Stack *s = malloc(sizeof(Stack));
    if (!s) return NULL;
    s->top = NULL;
    s->length = 0;
    s->compare = compare;
    s->print = print;
    return s;
}

StackStatus stack_push(Stack *s, void *data) {
    if (!s || !data) return STACK_ERR_MALLOC;

    SNode *new_node = malloc(sizeof(SNode));
    if (!new_node) return STACK_ERR_MALLOC;

    new_node->data = data;
    new_node->next = s->top;
    s->top = new_node;
    s->length++;
    return STACK_SUCCESS;
}

StackStatus stack_pop(Stack *s, void **out_data) {
    if (!s || !out_data) return STACK_ERR_EMPTY;
    if (!s->top) return STACK_ERR_EMPTY;

    SNode *old_top = s->top;
    *out_data = old_top->data;
    s->top = old_top->next;
    free(old_top);
    s->length--;
    return STACK_SUCCESS;
}

void *stack_peek(const Stack *s) {
    if (!s || !s->top) return NULL;
    return s->top->data;
}

size_t stack_length(const Stack *s) {
    if (!s) return 0;
    return s->length;
}

void stack_print(const Stack *s) {
    if (!s) return;
    if (!s->print) {
        printf("Stack: (no print function set)\n");
        return;
    }
    SNode *curr = s->top;
    printf("Stack (top -> bottom): ");
    while (curr) {
        if (curr->data) s->print(curr->data);
        else printf("(null)");
        printf(" -> ");
        curr = curr->next;
    }
    printf("NULL\n");
}

void stack_destroy(Stack *s, FreeFunc free_data) {
    if (!s) return;
    void *data;
    while (stack_pop(s, &data) == STACK_SUCCESS) {
        if (free_data) free_data(data);
    }
    free(s);
}
