#ifndef SHAPES_H
#define SHAPES_H

struct point {
    int x;
    int y;
};

struct rect {
    struct point top_left;   /* a struct can hold another struct */
    int width;
    int height;
};

/* Two layouts holding the same three values; they differ in size. */
struct spread {
    char a;
    int n;
    char b;
};

struct tight {
    int n;
    char a;
    char b;
};

/* Build a point from two numbers and return it (by value). */
struct point point_make(int x, int y);

/* width * height. */
int rect_area(const struct rect *r);

/* 1 if p is inside r, else 0. The left and top edges are inside; the right
   and bottom edges (x == left + width, y == top + height) are outside. */
int rect_contains(const struct rect *r, struct point p);

/* Move r by dx to the right and dy down. */
void rect_move(struct rect *r, int dx, int dy);

#endif
