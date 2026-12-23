#include "shapes.h"

struct point point_make(int x, int y)
{
    /* TODO 1: make a struct point, set its two fields and return it. */
    struct point p = {0, 0};
    (void)x;
    (void)y;
    return p;
}

int rect_area(const struct rect *r)
{
    /* TODO 2: return the width times the height. */
    (void)r;
    return 0;
}

int rect_contains(const struct rect *r, struct point p)
{
    /* TODO 3: return 1 when p is inside r (see shapes.h for the edges), else 0. */
    (void)r;
    (void)p;
    return 0;
}

void rect_move(struct rect *r, int dx, int dy)
{
    /* TODO 4: add dx to the left edge and dy to the top edge. */
    (void)r;
    (void)dx;
    (void)dy;
}
