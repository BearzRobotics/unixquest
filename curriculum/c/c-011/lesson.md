# Memory on the heap: malloc and free

## What you will learn

- The three places a C program keeps data: the **stack**, the **heap** and static memory.
- How to ask for memory at run time with `malloc` and `realloc`, and give it back with `free`.
- Why every `malloc` needs a matching `free`, and what a **leak** is.
- The classic mistakes: use after free, double free, forgetting to check for `NULL`.
- How a growing array works by doubling.

## Before you start

Finish "Structs". You know pointers, `sizeof` and `->`.

## Words you will meet

- **Stack**: memory for local variables. It is created when a function is called and gone when
  it returns.
- **Heap**: a large pool of memory you ask for yourself. It lasts until you give it back.
- **`malloc(n)`**: reserve `n` bytes on the heap and return a pointer to them, or `NULL` if there
  is no room.
- **`realloc(p, n)`**: resize a block to `n` bytes. It may move the data; use the pointer it
  returns. `realloc(NULL, n)` works like `malloc(n)`.
- **`free(p)`**: give the block back. `free(NULL)` is allowed and does nothing.
- **Leak**: heap memory that was never freed and can no longer be reached.
- **Use after free**: reading or writing a block after `free`. Undefined behaviour.
- **Double free**: freeing the same block twice. Also undefined behaviour.
- **Capacity** and **length**: how many elements fit, and how many are in use.
- **Amortised**: averaged over many operations. Doubling makes `push` cheap on average.

## Background

Every local variable is on the **stack**, which disappears when the function ends. When you do
not know in advance how much you need, or it must outlive the function, you use the **heap**:

```text
   high addresses
   +---------------------+
   |       stack         |   locals, return addresses      grows down
   |         |           |
   |         v           |
   |                     |
   |         ^           |
   |         |           |
   |       heap          |   malloc/free live here          grows up
   +---------------------+
   |  .bss  .data        |   globals and static variables
   |  .text .rodata      |   code and constants
   +---------------------+
   low addresses
```

`malloc` gives you bytes and **no promise about their contents**. Always check for `NULL`:

```text
   int *p = malloc(4 * sizeof *p);   /* room for 4 ints */
   if (p == NULL) { /* out of memory: report and stop */ }
   p[0] = 7;
   free(p);                          /* give it back */
   p = NULL;                         /* so a later mistake is a visible NULL, not a stale pointer */
```

`sizeof *p` rather than `sizeof(int)` keeps the size right if the type of `p` changes.

A growing array (`struct vec`) does this each time it is full: ask for double the room, copy,
carry on. Capacity goes 2, 4, 8, 16:

```text
   push 1:  cap 0 -> need room -> realloc to 2
        data: [1][ ]
   push 2:  fits
        data: [1][2]
   push 3:  full (len == cap) -> realloc to 4  (the old block may move)
        data: [1][2][3][ ]
   push 5:  full again -> realloc to 8 ...
```

Why double rather than add one each time? Adding one copies the whole array on every push.
Doubling copies rarely, so the average cost of a push stays small.

Mistakes, in order of how often they bite:

```text
   free(p); ... p[0] = 1;     use after free: writes into memory that now belongs to someone else
   free(p); free(p);          double free: corrupts the allocator, often crashes
   p = malloc(...);           then p = malloc(...) again without free: the first block leaks
   q = realloc(q, n);         if it fails q becomes NULL and the old block leaks: use a second variable
```

## Walkthrough

**Step 1.** Read `vec.h`, `vec.c` and `main.c`. `main` pushes 1 to 10 and prints a line each time
the capacity changes.

**Step 2.** Build the unfinished program. It exits with status 1 on purpose, so `|| true` keeps your shell going:

```console
$ clang -Wall -Wextra -o vec main.c vec.c
$ ./vec || true
push failed
```

**Step 3.** `vec_push`. First make room if the array is full. Use a **second variable** for the
result of `realloc`, so that if it fails you still hold the old block:

```text
int vec_push(struct vec *v, int value)
{
    if (v->len == v->cap) {
        int newcap = v->cap == 0 ? 2 : v->cap * 2;
        int *bigger = realloc(v->data, (size_t)newcap * sizeof *bigger);
        if (bigger == NULL) {
            return -1;
        }
        v->data = bigger;
        v->cap = newcap;
    }
    v->data[v->len] = value;
    v->len++;
    return 0;
}
```

`v->data` is `NULL` at the start, and `realloc(NULL, n)` behaves like `malloc(n)`, so the same
line handles the first push.

**Step 4.** `vec_free`: free, then reset every field so the struct is safe to reuse:

```text
void vec_free(struct vec *v)
{
    free(v->data);
    v->data = NULL;
    v->len = 0;
    v->cap = 0;
}
```

**Step 5.** Build, run and save:

```text
$ clang -Wall -Wextra -o vec main.c vec.c
$ ./vec
grow to 2
grow to 4
grow to 8
grow to 16
len=10 cap=16
get(3)=4
sum=55
freed=1
$ ./vec > result.txt
```

Ten elements needed capacity 16: the room doubled four times. `get(3)` is the fourth element, `4`.

**Step 6 (optional).** Leaks do not show in the output. Tools such as `valgrind` or the
compiler's AddressSanitizer (`-fsanitize=address`) report them, if they are installed and
supported on your system. They are not required here; the lab may not have them. Always read
your own code and ask of each `malloc`: "where is the matching `free`?"

## Your task

1. Complete the three TODO steps in `vec.c`.
2. Build with `clang -Wall -Wextra` into `vec`.
3. Run it and save the output in `result.txt`.

## If something goes wrong

- **`Segmentation fault`.** You wrote to `v->data[v->len]` without first making room, or you
  used the pointer `realloc` replaced. After a successful `realloc` use only the new pointer.
- **`push failed`.** `vec_push` still returns -1: finish TODO 1 and 2.
- **`grow to 1`, `grow to 2`, ...** You added one instead of doubling.
- **`freed=0`.** `vec_free` must set `data` to `NULL` and `len`, `cap` to 0.
- **`warning: ... sign conversion`** about `size_t`: cast the count as shown.
- **Doubling from 0 stays 0.** `0 * 2` is 0; that is why the first size is 2.

## How to know it worked

`vec` exists and `result.txt` holds the eight lines shown. Choose Validate my work in the lab menu.

## Further reference

- `man 3 malloc` (which also describes `free`, `calloc` and `realloc`).
