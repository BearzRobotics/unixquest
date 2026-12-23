#include <stdio.h>
#include "vec.h"

int main(void)
{
    struct vec v;
    int last_cap = 0;
    int total = 0;

    vec_init(&v);
    for (int i = 1; i <= 10; i++) {
        if (vec_push(&v, i) != 0) {
            printf("push failed\n");
            return 1;
        }
        if (v.cap != last_cap) {
            printf("grow to %d\n", v.cap);
            last_cap = v.cap;
        }
    }
    printf("len=%d cap=%d\n", v.len, v.cap);
    printf("get(3)=%d\n", vec_get(&v, 3));
    for (int i = 0; i < v.len; i++) {
        total += vec_get(&v, i);
    }
    printf("sum=%d\n", total);

    vec_free(&v);
    printf("freed=%d\n", v.data == NULL && v.len == 0 && v.cap == 0);
    return 0;
}
