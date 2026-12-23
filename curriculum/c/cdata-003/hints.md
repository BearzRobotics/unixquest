# Hints

1. Full when `q->count == QUEUE_CAPACITY`; empty when `q->count == 0`.
2. The slot for a new item: `(q->head + q->count) % QUEUE_CAPACITY`.
3. Pop reads `q->items[q->head]` first, then moves `head` with `(q->head + 1) % QUEUE_CAPACITY`, then `count--`.
4. Build with `clang -Wall -Wextra -o queue main.c queue.c`.
