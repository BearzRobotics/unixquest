#include <stdlib.h>
#include "list.h"

void list_init(struct list *l)
{
    l->head = NULL;
    l->count = 0;
}

int list_push_front(struct list *l, int value)
{
    /* TODO 1: allocate a node, set its value, point its next at the old head,
       make it the new head, add one to count. Return -1 if malloc fails. */
    (void)l;
    (void)value;
    return -1;
}

int list_append(struct list *l, int value)
{
    /* TODO 2: allocate a node with next = NULL. If the list is empty it
       becomes the head; otherwise walk to the last node and link it there. */
    (void)l;
    (void)value;
    return -1;
}

int list_remove(struct list *l, int value)
{
    /* TODO 3: find the first node holding value, make the link that pointed
       at it skip over it, free it, subtract one from count, return 0.
       Return -1 if there is no such node. Mind the case where it is the head. */
    (void)l;
    (void)value;
    return -1;
}

void list_reverse(struct list *l)
{
    /* TODO 4: walk the list once, turning every next pointer around. */
    (void)l;
}

void list_free(struct list *l)
{
    /* TODO 5: free every node (take next BEFORE you free), then reset the list. */
    (void)l;
}
