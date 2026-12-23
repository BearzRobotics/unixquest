#include <stdlib.h>
#include "vec.h"

void vec_init(struct vec *v)
{
    v->data = NULL;
    v->len = 0;
    v->cap = 0;
}

int vec_push(struct vec *v, int value)
{
    /* TODO 1: if len == cap there is no room. Work out the new capacity
       (2 if cap is 0, otherwise double it), ask for that much memory with
       realloc, and if it returns NULL return -1. Otherwise store the new
       pointer and capacity.
       TODO 2: store value at index len, add one to len, return 0. */
    (void)v;
    (void)value;
    return -1;
}

int vec_get(const struct vec *v, int i)
{
    return v->data[i];
}

void vec_free(struct vec *v)
{
    /* TODO 3: free the memory, then reset data to NULL and len and cap to 0. */
    (void)v;
}
