# Solution

`queue.c`:

```text
#include "queue.h"

void queue_init(struct queue *q)
{
    q->head = 0;
    q->count = 0;
}

int queue_push(struct queue *q, int value)
{
    if (q->count == QUEUE_CAPACITY) {
        return -1;
    }
    q->items[(q->head + q->count) % QUEUE_CAPACITY] = value;
    q->count++;
    return 0;
}

int queue_pop(struct queue *q, int *out)
{
    if (q->count == 0) {
        return -1;
    }
    *out = q->items[q->head];
    q->head = (q->head + 1) % QUEUE_CAPACITY;
    q->count--;
    return 0;
}
```

```text
$ clang -Wall -Wextra -o queue main.c queue.c
$ ./queue > result.txt
```
