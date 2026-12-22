#include "stack.h"

void stack_init(struct stack *s)
{
    s->top = 0;
}

int stack_push(struct stack *s, int value)
{
    /* TODO 1: if the stack is full, return -1. */
    /* TODO 2: store value in the next free slot, move top up by one, return 0. */
    (void)s;
    (void)value;
    return -1;
}

int stack_pop(struct stack *s, int *out)
{
    /* TODO 3: if the stack is empty, return -1. */
    /* TODO 4: move top down by one, store the item there in *out, return 0. */
    (void)s;
    (void)out;
    return -1;
}
