#include <stdio.h>
#include "ptrs.h"

int main(void)
{
    int x = 1;
    int y = 2;
    int v[4] = {3, 9, 4, 1};

    swap(&x, &y);
    printf("x=%d y=%d\n", x, y);
    printf("sum=%d\n", sum(v, 4));

    int *p = largest(v, 4);
    printf("largest=%d at index %d\n", *p, (int)(p - v));
    *p *= 2;
    printf("v[1]=%d\n", v[1]);
    printf("size=%zu count=%zu\n", sizeof v, sizeof v / sizeof v[0]);
    return 0;
}
