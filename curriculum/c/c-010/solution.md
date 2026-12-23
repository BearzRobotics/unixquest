# Solution

`shapes.c`:

```text
#include "shapes.h"

struct point point_make(int x, int y)
{
    struct point p;
    p.x = x;
    p.y = y;
    return p;
}

int rect_area(const struct rect *r)
{
    return r->width * r->height;
}

int rect_contains(const struct rect *r, struct point p)
{
    return p.x >= r->top_left.x && p.x < r->top_left.x + r->width &&
           p.y >= r->top_left.y && p.y < r->top_left.y + r->height;
}

void rect_move(struct rect *r, int dx, int dy)
{
    r->top_left.x += dx;
    r->top_left.y += dy;
}
```

```text
$ clang -Wall -Wextra -o shapes main.c shapes.c
$ ./shapes > result.txt
```
