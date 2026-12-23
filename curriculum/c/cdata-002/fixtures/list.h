#ifndef LIST_H
#define LIST_H

struct node {
    int value;
    struct node *next;   /* the next node, or NULL at the end */
};

struct list {
    struct node *head;   /* the first node, or NULL when empty */
    int count;
};

void list_init(struct list *l);

/* Add a new node at the front. Returns 0, or -1 if memory ran out. */
int list_push_front(struct list *l, int value);

/* Add a new node at the end. Returns 0, or -1 if memory ran out. */
int list_append(struct list *l, int value);

/* Remove the first node holding value and free it. Returns 0, or -1 if not found. */
int list_remove(struct list *l, int value);

/* Turn the list around by changing the links. No new nodes. */
void list_reverse(struct list *l);

/* Free every node and leave the list empty. */
void list_free(struct list *l);

#endif
