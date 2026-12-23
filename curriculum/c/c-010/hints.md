# Hints

1. `point_make`: declare `struct point p;`, assign `p.x` and `p.y`, return `p`.
2. Through a pointer use `->`: `r->width * r->height`.
3. `rect_contains`: four comparisons joined with `&&`; use `<` (not `<=`) for the right and bottom edges. Right edge is `r->top_left.x + r->width`.
4. `rect_move`: `r->top_left.x += dx;` and the same for y.
5. `clang -Wall -Wextra -o shapes main.c shapes.c`, then `./shapes > result.txt`.
