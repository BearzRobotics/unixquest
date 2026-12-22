#include <stdio.h>
#include "stack.h"

int main(void)
{
    struct stack s;
    int v;

    stack_init(&s);
    for (int i = 1; i <= 5; i++) {
        int r = stack_push(&s, i * 10);
        printf("push %d -> %s\n", i * 10, r == 0 ? "ok" : "full");
    }
    while (stack_pop(&s, &v) == 0) {
        printf("pop -> %d\n", v);
    }
    printf("pop -> empty\n");
    return 0;
}
