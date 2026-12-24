# A linked list

## What you will learn

- What a **linked list** is: nodes joined by pointers, each one allocated on its own.
- How to add at the front, add at the end, remove from the middle and reverse, by changing
  pointers only.
- Why the pointer-to-pointer trick makes removal simpler.
- When a list is better than an array, and when it is worse.

## Before you start

Finish "Memory on the heap" and "A stack in an array". You need `malloc`, `free`, structs and
`->`.

## Words you will meet

- **Node**: one element of the list: a value and a pointer to the next node.
- **Head**: the first node. The list is just a pointer to it (and here a count).
- **`NULL`**: the next pointer of the last node: "nothing follows".
- **Link**: the pointer that connects one node to the next.
- **Traverse**: walk the list from the head, following `next`.
- **Pointer to a pointer** (`struct node **`): the address of a link, so you can change what it
  points to.
- **O(1)** and **O(n)**: "constant time" (the same work however long the list) and "time grows
  with the length".

## Background

An array keeps its elements side by side. A linked list gives every element its own heap block
and links them:

```text
   struct list                    nodes live anywhere on the heap
  +--------------+
  | head ------------+
  | count = 3    |   |
  +--------------+   v
                  +-------+-------+     +-------+-------+     +-------+-------+
                  |   3   | next -----> |   2   | next -----> |   1   | next ----> NULL
                  +-------+-------+     +-------+-------+     +-------+-------+
                    value   link          value   link          value   link
```

**Push at the front** needs no walking. The new node points at the old head, and the head
points at the new node:

```text
   before:   head --> [2] --> [1] --> NULL

   n = malloc(...);   n->value = 3;
   n->next = head;                      [3] --> [2] --> [1] --> NULL
   head = n;                  head --> [3] --> [2] --> [1] --> NULL      (two pointer writes)
```

**Append** has to walk to the last node (the one whose `next` is `NULL`), which takes time
proportional to the length: O(n).

**Remove** must change **the link that points at** the doomed node. That link is either `head`
(if the node is first) or the `next` of the node before it. Holding the address of the link
treats both the same:

```text
   remove 2 from  head --> [3] --> [2] --> [1] --> NULL

   link = &head                 *link is [3]    not it, so  link = &[3].next
   link = &[3].next             *link is [2]    found!
        dead = *link;           (remember the node)
        *link = dead->next;     [3].next now points at [1]:   [3] --> [1]
        free(dead);             [2] is gone
```

**Reverse** walks once and flips each arrow, remembering where it came from:

```text
   prev = NULL   cur = [3]-->[1]-->NULL
   each step:
       next = cur->next;
       cur->next = prev;
       prev = cur;
       cur = next;

   NULL <-- [3]     [1] --> NULL        after first step
   NULL <-- [3] <-- [1]                 after second step; head = prev = [1]
```

Array against list: an array gives instant access to element `i` and uses less memory; a list
inserts and removes in the middle without moving the other elements, but reaching element `i`
means walking. Lists are also a building block for queues, free lists and hash table buckets.

## Walkthrough

**Step 1.** Read `list.h`, `list.c` and `main.c`. `main` builds a list, removes and reverses, and
prints it each time with its count.

**Step 2.** Build the unfinished program. Every function returns -1 or does nothing:

```console
$ clang -Wall -Wextra -o list main.c list.c
$ ./list
[] count=0
[] count=0
removed 2: -1
[] count=0
removed 3: -1
[] count=0
removed 7: -1
[] count=0
reversed: [] count=0
freed=1
```

**Step 3.** `list_push_front`:

```text
int list_push_front(struct list *l, int value)
{
    struct node *n = malloc(sizeof *n);
    if (n == NULL) {
        return -1;
    }
    n->value = value;
    n->next = l->head;
    l->head = n;
    l->count++;
    return 0;
}
```

**Step 4.** `list_append`. An empty list is a special case: the new node is the head:

```text
int list_append(struct list *l, int value)
{
    struct node *n = malloc(sizeof *n);
    if (n == NULL) {
        return -1;
    }
    n->value = value;
    n->next = NULL;
    if (l->head == NULL) {
        l->head = n;
    } else {
        struct node *last = l->head;
        while (last->next != NULL) {
            last = last->next;
        }
        last->next = n;
    }
    l->count++;
    return 0;
}
```

**Step 5.** `list_remove`, with the address of the link:

```text
int list_remove(struct list *l, int value)
{
    struct node **link = &l->head;
    while (*link != NULL) {
        if ((*link)->value == value) {
            struct node *dead = *link;
            *link = dead->next;
            free(dead);
            l->count--;
            return 0;
        }
        link = &(*link)->next;
    }
    return -1;
}
```

(If you prefer, keep a `prev` pointer instead and treat "remove the head" as its own case. The
result is the same.)

**Step 6.** `list_reverse`:

```text
void list_reverse(struct list *l)
{
    struct node *prev = NULL;
    struct node *cur = l->head;
    while (cur != NULL) {
        struct node *next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    l->head = prev;
}
```

**Step 7.** `list_free`. Read `next` **before** freeing the node, because after `free` the node is
gone:

```text
void list_free(struct list *l)
{
    struct node *cur = l->head;
    while (cur != NULL) {
        struct node *next = cur->next;
        free(cur);
        cur = next;
    }
    l->head = NULL;
    l->count = 0;
}
```

**Step 8.** Build, run and save:

```text
$ clang -Wall -Wextra -o list main.c list.c
$ ./list
[3 2 1] count=3
[3 2 1 9] count=4
removed 2: 0
[3 1 9] count=3
removed 3: 0
[1 9] count=2
removed 7: -1
[1 9] count=2
reversed: [9 1] count=2
freed=1
$ ./list > result.txt
```

Removing 3 was the head; removing 7 changed nothing because it is not there.

## Your task

1. Complete the five TODO functions in `list.c`.
2. Build with `clang -Wall -Wextra` into `list`.
3. Run it and save the output in `result.txt`.

## If something goes wrong

- **`Segmentation fault` in `list_free`.** You used `cur->next` after `free(cur)`. Save it first.
- **The list is cut short after a remove.** You freed the node but did not move the link past it.
- **Removing the first element fails or crashes.** The head is a link too; the pointer-to-pointer
  version handles it, or add a special case.
- **`count` is wrong.** Every add must add one and every successful remove must subtract one.
- **A reversed list prints one element.** After the loop `head` must be `prev`, the last node visited.

## How to know it worked

`list` exists and `result.txt` holds the ten lines shown. Choose Validate my work in the lab menu.

## Further reference

- Any data structures text, "singly linked list". The Linux kernel uses an intrusive doubly
  linked list (`include/linux/list.h`), a good next read.
