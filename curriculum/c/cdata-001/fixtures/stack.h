#ifndef STACK_H
#define STACK_H

#define STACK_CAPACITY 4

struct stack {
    int items[STACK_CAPACITY];
    int top;    /* how many items are in use, and so the next free slot */
};

void stack_init(struct stack *s);

/* Returns 0 on success, -1 if the stack is full. */
int stack_push(struct stack *s, int value);

/* Returns 0 on success and stores the value in *out. Returns -1 if empty. */
int stack_pop(struct stack *s, int *out);

#endif
