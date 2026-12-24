# Structs: your own data types

## What you will learn

- How a **struct** groups values of different types into one new type.
- How to read and write the fields with `.` and with `->`.
- How to pass a struct by value and by pointer, and when to use which.
- How structs are laid out in memory, and why **padding** makes some structs bigger than the
  sum of their fields.

## Before you start

Finish "Pointers and arrays". `r->width` is a pointer idea you met there (`s->top`).

## Words you will meet

- **Struct**: a type made of named **fields**: `struct point { int x; int y; };`.
- **Field** (or member): one named part of a struct.
- **`.` and `->`**: `p.x` reads a field of a struct you have; `r->width` reads a field through a
  **pointer** to a struct. `r->width` is a shorter way to write `(*r).width`.
- **Initialiser**: values in braces: `struct rect r = { point_make(2, 3), 4, 3 };` sets the
  fields in order.
- **Pass by value**: the function gets a **copy** of the whole struct.
- **`sizeof`**: the number of bytes of a type.
- **Alignment**: many CPUs want an `int` to start at an address that is a multiple of 4.
- **Padding**: unused bytes the compiler inserts to keep fields aligned.

## Background

Without structs you would carry `x` and `y` around separately. A struct keeps them together:

```text
   struct point {                    sizeof = 8
       int x;
       int y;
   };

   offset:    0         4
            +---------+---------+
   p:       |   x     |   y     |          p.x is at offset 0, p.y at offset 4
            +---------+---------+
```

Structs can hold structs. A `rect` holds a `point`, then two ints:

```text
   struct rect {                     sizeof = 16
       struct point top_left;
       int width;
       int height;
   };

   offset:    0         4         8         12
            +---------+---------+---------+---------+
   r:       | top_left.x | top_left.y | width | height |
            +---------+---------+---------+---------+
              \_________ point _______/
```

Passing `struct rect` by value copies 16 bytes on every call. Passing `const struct rect *`
copies one address (8 bytes) and lets the function see the original; `const` promises not to
change it. A function that **does** change it, such as `rect_move`, takes a plain pointer.

Padding. The compiler places each field at a multiple of its own size:

```text
   struct spread {                   sizeof = 12
       char a;
       int n;
       char b;
   };

   offset:  0    1  2  3    4         8    9  10 11
          +----+--+--+--+---------+----+--+--+--+
          | a  |  padding |   n    | b  |  padding |
          +----+--+--+--+---------+----+--+--+--+
                 (3 bytes lost)          (3 bytes lost: the whole struct is a multiple of 4)

   struct tight {                    sizeof = 8
       int n;
       char a;
       char b;
   };

   offset:  0         4    5    6  7
          +---------+----+----+--+--+
          |   n     | a  | b  | pad |
          +---------+----+----+--+--+
```

Same three values, 12 bytes against 8. Putting larger fields first often saves space. (These
sizes are for common 32- and 64-bit systems; the language does not promise them, which is
why you measure with `sizeof`.)

## Walkthrough

**Step 1.** Read `shapes.h`, `shapes.c` and `main.c`.

**Step 2.** Build and run the unfinished program:

```console
$ clang -Wall -Wextra -o shapes main.c shapes.c
$ ./shapes
p=(0,0)
area=0
inside=0
outside=0
edge=0
moved=(0,0)
point=8 rect=16
spread=12 tight=8
```

The last two lines are already right: the sizes do not depend on your code.

**Step 3.** `point_make`: make a local struct, fill the fields, return it (a copy goes back):

```text
struct point point_make(int x, int y)
{
    struct point p;
    p.x = x;
    p.y = y;
    return p;
}
```

**Step 4.** `rect_area`: `r` is a pointer, so use `->`:

```text
int rect_area(const struct rect *r)
{
    return r->width * r->height;
}
```

**Step 5.** `rect_contains`. A point is inside when it is not left of or above the rectangle, and
it is **before** the right and bottom edges. `p` is a copy (a value), so it uses `.`; `r` is a
pointer, so it uses `->`:

```text
int rect_contains(const struct rect *r, struct point p)
{
    return p.x >= r->top_left.x && p.x < r->top_left.x + r->width &&
           p.y >= r->top_left.y && p.y < r->top_left.y + r->height;
}
```

A comparison gives 1 or 0 in C, so returning the whole expression works.

**Step 6.** `rect_move`: change the original through the pointer:

```text
void rect_move(struct rect *r, int dx, int dy)
{
    r->top_left.x += dx;
    r->top_left.y += dy;
}
```

**Step 7.** Build, run and save:

```text
$ clang -Wall -Wextra -o shapes main.c shapes.c
$ ./shapes
p=(3,4)
area=12
inside=1
outside=0
edge=0
moved=(5,6)
point=8 rect=16
spread=12 tight=8
$ ./shapes > result.txt
```

`edge=0`: the point (6,4) has x = 2 + 4, exactly on the right edge, which counts as outside.

## Your task

1. Complete the four TODO functions in `shapes.c`.
2. Build with `clang -Wall -Wextra` into `shapes`.
3. Run it and save the output in `result.txt`.

## If something goes wrong

- **`error: member reference type 'struct rect *' is a pointer; did you mean to use '->'?`** Use
  `->` with pointers and `.` with structs.
- **`edge=1`.** Your `rect_contains` uses `<=` for the right or bottom edge.
- **`moved=(2,3)`.** The function changed a copy. It must take a pointer (it does) and write
  through it.
- **`area=12` but `inside=0`.** Check the comparisons: all four must hold at once (`&&`).
- **`spread` or `tight` differ on your machine.** On unusual systems sizes can differ; the
  lesson targets common 32- and 64-bit systems.

## How to know it worked

`shapes` exists and `result.txt` holds the eight lines shown. Choose Validate my work in the lab menu.

## Further reference

- The C standard on structure layout; `man 3 offsetof` (a macro that gives a field's offset).
