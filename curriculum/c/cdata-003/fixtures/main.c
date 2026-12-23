#include <stdio.h>
#include "queue.h"

int main(void)
{
    struct queue q;
    int v;

    queue_init(&q);
    for (int i = 1; i <= 5; i++) {
        int r = queue_push(&q, i * 10);
        printf("push %d -> %s\n", i * 10, r == 0 ? "ok" : "full");
    }
    for (int i = 0; i < 2; i++) {
        if (queue_pop(&q, &v) == 0) {
            printf("pop -> %d\n", v);
        }
    }
    queue_push(&q, 50);
    queue_push(&q, 60);
    printf("head=%d count=%d\n", q.head, q.count);
    while (queue_pop(&q, &v) == 0) {
        printf("pop -> %d\n", v);
    }
    printf("pop -> empty\n");
    return 0;
}
