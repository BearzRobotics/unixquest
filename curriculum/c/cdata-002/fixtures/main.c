#include <stdio.h>
#include "list.h"

static void show(const char *label, const struct list *l)
{
    printf("%s[", label);
    for (const struct node *n = l->head; n != NULL; n = n->next) {
        printf(n == l->head ? "%d" : " %d", n->value);
    }
    printf("] count=%d\n", l->count);
}

int main(void)
{
    struct list l;
    list_init(&l);

    list_push_front(&l, 1);
    list_push_front(&l, 2);
    list_push_front(&l, 3);
    show("", &l);

    list_append(&l, 9);
    show("", &l);

    printf("removed 2: %d\n", list_remove(&l, 2));
    show("", &l);
    printf("removed 3: %d\n", list_remove(&l, 3));
    show("", &l);
    printf("removed 7: %d\n", list_remove(&l, 7));
    show("", &l);

    list_reverse(&l);
    show("reversed: ", &l);

    list_free(&l);
    printf("freed=%d\n", l.head == NULL && l.count == 0);
    return 0;
}
