# A queue in a ring buffer

## What you will learn

- What a **queue** is: first in, first out (FIFO), the opposite order to a stack.
- How a fixed array can be used as a **ring** so that no element is ever moved.
- The **modulo** operator `%` for wrapping an index round to the start.
- Where ring buffers are used: keyboard input, network packets, pipes.

## Before you start

Finish "A stack in an array". The queue uses the same ideas (an array, a counter, full and
empty checks).

## Words you will meet

- **Queue**: items leave in the order they arrived, like people in a line.
- **FIFO**: first in, first out. A stack is LIFO.
- **Enqueue** (push) and **dequeue** (pop): add at the back, remove from the front.
- **Ring buffer** (circular buffer): an array treated as a loop, where the end joins the start.
- **Head**: where the oldest item is, the next one to leave.
- **Modulo** (`%`): the remainder of a division. `6 % 4` is `2`, `4 % 4` is `0`. It wraps a
  number into the range `0` to `capacity - 1`.
- **Wrap around**: going past the last slot returns to slot 0.

## Background

You could make a queue from a stack-like array, but removing from the front would mean
shifting every other item down. A ring avoids that: remove by moving the **head** forward.

```text
   QUEUE_CAPACITY = 4        head = index of the oldest item     count = items stored

   after push 10, 20, 30, 40:         head=0 count=4  (full)
       index:   0    1    2    3
              +----+----+----+----+
       items: | 10 | 20 | 30 | 40 |
              +----+----+----+----+
               ^head

   pop, pop (10 and 20 leave; nothing moves, head advances):   head=2 count=2
              +----+----+----+----+
              | 10 | 20 | 30 | 40 |     slots 0 and 1 are free again
              +----+----+----+----+
                         ^head

   push 50: goes at (head + count) % 4 = (2 + 2) % 4 = 0      <- wraps to the start!
   push 60: goes at (2 + 3) % 4 = 1
              +----+----+----+----+
              | 50 | 60 | 30 | 40 |     head=2 count=4 (full again)
              +----+----+----+----+
                         ^head
   order out:  30  40  50  60     (the order they were pushed)
```

Two formulas do everything:

```text
   where the next new item goes:   (head + count) % CAPACITY
   advancing the head on pop:      head = (head + 1) % CAPACITY
```

Why `count` rather than a `tail` index? With only `head` and `tail` a **full** queue and an
**empty** one both have `head == tail`. A separate count tells them apart.

## Walkthrough

**Step 1.** Read `queue.h`, `queue.c` and `main.c`. `main` pushes five items into a queue of
four, pops two, pushes two more (so the ring wraps), shows `head` and `count`, then pops
until empty.

**Step 2.** Build the unfinished program:

```console
$ clang -Wall -Wextra -o queue main.c queue.c
$ ./queue
push 10 -> full
push 20 -> full
push 30 -> full
push 40 -> full
push 50 -> full
head=0 count=0
pop -> empty
```

**Step 3.** `queue_push`:

```text
int queue_push(struct queue *q, int value)
{
    if (q->count == QUEUE_CAPACITY) {
        return -1;
    }
    q->items[(q->head + q->count) % QUEUE_CAPACITY] = value;
    q->count++;
    return 0;
}
```

**Step 4.** `queue_pop`:

```text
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

**Step 5.** Build, run, save:

```text
$ clang -Wall -Wextra -o queue main.c queue.c
$ ./queue
push 10 -> ok
push 20 -> ok
push 30 -> ok
push 40 -> ok
push 50 -> full
pop -> 10
pop -> 20
head=2 count=4
pop -> 30
pop -> 40
pop -> 50
pop -> 60
pop -> empty
$ ./queue > result.txt
```

Look at `head=2 count=4`: the queue is full, yet the oldest item sits at index 2. The ring has
wrapped. The pops give 30, 40, 50, 60: first in, first out.

## Your task

1. Complete the four TODO steps in `queue.c`.
2. Build with `clang -Wall -Wextra` into `queue`.
3. Run it and save the output in `result.txt`.

## If something goes wrong

- **`pop -> 10` then `pop -> 10` again.** `queue_pop` did not advance `head`.
- **A crash or odd values after `push 50`.** You used `head + count` without `% QUEUE_CAPACITY`,
  so the index went past the array.
- **`push 50 -> ok` for the fifth push.** The full check is missing.
- **Items come out in reverse.** That is a stack. Read from `head`, not from the end.
- **`head=0 count=4`.** `head` never moved on pop.

## How to know it worked

`queue` exists and `result.txt` holds the thirteen lines shown. Choose Validate my work in the lab menu.

## Further reference

- Ring buffers are everywhere: the kernel's keyboard buffer, `pipe` buffers, audio and
  network drivers. They have a fixed size, so they never need `malloc`.
