#ifndef VEC_H
#define VEC_H

/* A growing array of ints. */
struct vec {
    int *data;   /* the elements, on the heap (NULL when empty) */
    int len;     /* how many elements are in use */
    int cap;     /* how many fit before it must grow */
};

void vec_init(struct vec *v);

/* Add value at the end, making room first if it is full. The room doubles:
   2, 4, 8, 16 ... Returns 0 on success, -1 if memory ran out. */
int vec_push(struct vec *v, int value);

/* Element number i (0 is the first). */
int vec_get(const struct vec *v, int i);

/* Give the memory back and leave the vec empty and safe to reuse. */
void vec_free(struct vec *v);

#endif
