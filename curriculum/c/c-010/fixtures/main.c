#include <stdio.h>
#include "shapes.h"

int main(void)
{
    struct point p = point_make(3, 4);
    printf("p=(%d,%d)\n", p.x, p.y);

    struct rect r = { point_make(2, 3), 4, 3 };
    printf("area=%d\n", rect_area(&r));
    printf("inside=%d\n", rect_contains(&r, point_make(4, 5)));
    printf("outside=%d\n", rect_contains(&r, point_make(10, 10)));
    printf("edge=%d\n", rect_contains(&r, point_make(6, 4)));

    rect_move(&r, 3, 3);
    printf("moved=(%d,%d)\n", r.top_left.x, r.top_left.y);

    printf("point=%zu rect=%zu\n", sizeof(struct point), sizeof(struct rect));
    printf("spread=%zu tight=%zu\n", sizeof(struct spread), sizeof(struct tight));
    return 0;
}
