#ifndef QUEUE_H
#define QUEUE_H

#define QUEUE_CAPACITY 4

/* A queue in a ring: first in, first out. */
struct queue {
    int items[QUEUE_CAPACITY];
    int head;     /* index of the OLDEST item */
    int count;    /* how many items are stored */
};

void queue_init(struct queue *q);

/* Add at the back. Returns 0, or -1 if the queue is full. */
int queue_push(struct queue *q, int value);

/* Take from the front and store it in *out. Returns 0, or -1 if empty. */
int queue_pop(struct queue *q, int *out);

#endif
