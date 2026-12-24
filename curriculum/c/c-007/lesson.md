# Pointers and arrays

## What you will learn

- What a **pointer** is: a variable that holds the address of another value.
- How `&` (address of) and `*` (the value at an address) work.
- Why a function needs pointers to change its caller's variables.
- How arrays and pointers are related, and what **pointer arithmetic** means.
- How to return a pointer to an element, and how to measure an array with `sizeof`.

## Before you start

Finish "Functions, headers and separate files". You can write functions and compile several files.

## Words you will meet

- **Address**: the number that says where a value sits in memory.
- **Pointer**: a variable whose value is an address. `int *p` is "a pointer to an int".
- **`&x`**: the address of `x`. **`*p`**: the value that `p` points to ("dereferencing").
- **Pass by value**: C copies arguments into the function. Changing the copy does not change
  the original. To let a function change something, pass its address.
- **Pointer arithmetic**: `p + 1` is the address of the **next element**, not the next byte.
  C multiplies by the size of the element type.
- **`sizeof`**: how many bytes a type or variable takes.
- **`NULL`**: a pointer that points to nothing. Never dereference it.
- **`const`**: a promise not to change what a pointer points to (`const int *items`).

## Background

Every variable lives at an address. A pointer is a variable that stores one:

```text
   int x = 7;          int *p = &x;

   address:   0x1000        0x1008
            +--------+     +--------+
            |   7    |     | 0x1000 |   <- p holds the address of x
            +--------+     +--------+
                x              p

   *p      is 7        (follow the address)
   *p = 9  makes x 9   (write through the address)
```

An array is a row of elements one after another. The array's name acts as the address of
element 0:

```text
   int v[4] = {3, 9, 4, 1};         sizeof(int) = 4 bytes

   address:  0x2000  0x2004  0x2008  0x200c
           +-------+-------+-------+-------+
   v:      |   3   |   9   |   4   |   1   |
           +-------+-------+-------+-------+
   index:      0       1       2       3

   v        == &v[0] == 0x2000
   v + 1    == &v[1] == 0x2004     (4 bytes later: one int)
   *(v + 1) == v[1]  == 9          (v[i] is just *(v + i))
   &v[3] - v == 3                  (subtracting pointers counts elements)
```

C functions get **copies** of their arguments. That is why this does not work:

```text
/* swaps the copies only */
void bad_swap(int a, int b) {
    int t = a;
    a = b;
    b = t;
}

/* swaps the originals */
void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}
```

Writing through a pointer that points nowhere valid (`NULL`, or past the end of an array) is
**undefined behaviour**: a crash, silent damage or nothing visible.

## Walkthrough

**Step 1.** Read `ptrs.h`, `ptrs.c` and `main.c` (`cat` or `edit`). `main.c` swaps two ints,
adds up an array, finds the largest element through a pointer and doubles it in place.

**Step 2.** Build and run the unfinished program:

```console
$ clang -Wall -Wextra -o ptrs main.c ptrs.c
$ ./ptrs
x=1 y=2
sum=0
largest=3 at index 0
v[1]=9
size=16 count=4
```

Nothing is swapped, the sum is 0, and the "largest" is just the first element.

**Step 3.** `swap`. Keep the first value in a temporary variable (the `tmp` of the diagram
above), copy, copy back:

```text
void swap(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}
```

**Step 4.** `sum`. A loop over the indexes, and a running total:

```text
int sum(const int *items, int n)
{
    int total = 0;
    for (int i = 0; i < n; i++) {
        total += items[i];
    }
    return total;
}
```

**Step 5.** `largest`. Return the **address** of the best element so the caller can write
through it:

```text
int *largest(int *items, int n)
{
    int *best = items;
    for (int i = 1; i < n; i++) {
        if (items[i] > *best) {
            best = &items[i];
        }
    }
    return best;
}
```

**Step 6.** Build and run. `main` computes the index with `p - v` and doubles the element with
`*p *= 2`:

```text
$ clang -Wall -Wextra -o ptrs main.c ptrs.c
$ ./ptrs
x=2 y=1
sum=17
largest=9 at index 1
v[1]=18
size=16 count=4
$ ./ptrs > result.txt
```

`sizeof v` is 16 bytes (4 ints of 4 bytes), and `sizeof v / sizeof v[0]` is the element
count, 4. This works only where `v` is a real array, not inside a function that received a
pointer: there `sizeof items` is just the size of an address. That is why `sum` takes `n`.

## Your task

1. Complete `swap`, `sum` and `largest` in `ptrs.c`.
2. Build with `clang -Wall -Wextra` into `ptrs`.
3. Run it and save the output in `result.txt`.

## If something goes wrong

- **`x=1 y=2` after your swap.** You swapped `a` and `b` (the pointers) rather than `*a` and `*b`.
- **`sum` is wrong by one element.** Check the loop: `i < n`, not `i < n - 1` or `i <= n`.
- **`largest=3 at index 0`.** `largest` still returns `items`. Return `best`.
- **`warning: incompatible pointer types`.** You returned a value (`*best`) where an address is needed.
- **`Segmentation fault`.** A pointer pointed nowhere valid. Re-check which variable holds an address.

## How to know it worked

`ptrs` exists and `result.txt` holds the five lines shown above. Choose Validate my work in
the lab menu.

## Further reference

- The C standard on pointers and arrays; `man 3 printf` for `%zu` (a `size_t`).
