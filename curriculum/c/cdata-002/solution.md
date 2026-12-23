# Solution

`list.c`:

```text
#include <stdlib.h>
#include "list.h"

void list_init(struct list *l)
{
    l->head = NULL;
    l->count = 0;
}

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

```text
$ clang -Wall -Wextra -o list main.c list.c
$ ./list > result.txt
```
