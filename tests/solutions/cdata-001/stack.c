#include "stack.h"

void stack_init(struct stack *s)
{
    s->top = 0;
}

int stack_push(struct stack *s, int value)
{
    if (s->top == STACK_CAPACITY) {
        return -1;
    }
    s->items[s->top] = value;
    s->top++;
    return 0;
}

int stack_pop(struct stack *s, int *out)
{
    if (s->top == 0) {
        return -1;
    }
    s->top--;
    *out = s->items[s->top];
    return 0;
}
