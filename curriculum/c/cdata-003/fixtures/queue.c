#include "queue.h"

void queue_init(struct queue *q)
{
    q->head = 0;
    q->count = 0;
}

int queue_push(struct queue *q, int value)
{
    /* TODO 1: if the queue is full return -1.
       TODO 2: the new item goes at index (head + count) % QUEUE_CAPACITY.
       Store it there, add one to count and return 0. */
    (void)q;
    (void)value;
    return -1;
}

int queue_pop(struct queue *q, int *out)
{
    /* TODO 3: if the queue is empty return -1.
       TODO 4: store items[head] in *out, move head forward by one WRAPPING
       round at QUEUE_CAPACITY, subtract one from count and return 0. */
    (void)q;
    (void)out;
    return -1;
}
