# A stack in an array

## What you will learn

- What a **data type** is when you build it yourself: data plus the operations on it.
- What a **stack** is: last in, first out.
- How to hold a stack in a C `struct` with an array and an index.
- Why every operation must check for **full** and **empty** first.

## Before you start

Finish "Functions, headers and separate files" and "Editing text with the edit editor". You need
to compile two `.c` files together and to change a file with an editor (or `sed`).

## Words you will meet

- **Data type**: a kind of value together with the operations allowed on it. `int` has `+`.
  A type you build has operations you write.
- **Stack**: a collection where you add and remove at one end only. **LIFO**: last in, first
  out, like a pile of plates.
- **Push**: add an item on top. **Pop**: take the top item off.
- **`struct`**: a C type that groups several variables under one name.
- **Array**: a row of values of the same type, numbered from 0. `items[0]` is the first.
- **Index**: the number of an element in an array.
- **Pointer** (`*`): the address of a value. A function that must change your struct receives
  a pointer to it. `s->top` means "the `top` field of the struct `s` points to".
- **Capacity**: the most items the stack can hold. **Overflow**: pushing onto a full stack.
- **Underflow**: popping from an empty stack.

## Background

A stack allows two operations, and both work on the top:

```text
        push 30                         pop
           |                             ^
           v                             |
        +------+                      +------+
        |  30  |  <- top              |  30  |  <- comes off first
        +------+                      +------+
        |  20  |                      |  20  |
        +------+                      +------+
        |  10  |                      |  10  |
        +------+                      +------+
```

In C the simplest stack is a fixed array and a counter. The counter, `top`, is the number of
items in use. It is also the index of the next free slot:

```text
 struct stack s;     STACK_CAPACITY = 4

 after push(10), push(20), push(30):

   index:     0        1        2        3
          +--------+--------+--------+--------+
 items:   |   10   |   20   |   30   |  ????  |     ???? = garbage, not in use
          +--------+--------+--------+--------+
                                ^        ^
                                |        +-- top == 3: the next free slot
                                +----------- the newest item is items[top - 1]

 push(40) writes items[3], then top becomes 4  -> the array is full.
 push(50) must refuse: writing items[4] would be outside the array.

 pop(): top goes 4 -> 3, then it returns items[3] (40).
        Nothing is erased: the slot is simply free again.
```

Writing past the end of an array is **undefined behaviour**: it may crash, change another
variable, or seem to work. C does not check for you, so the stack checks before it writes.
That check is the heart of this lesson.

## Walkthrough

**Step 1.** Read `stack.h`. It describes the data (`struct stack`) and the operations
(`stack_init`, `stack_push`, `stack_pop`). The comments say what each one returns. Functions
here return 0 for success and -1 for failure, the Unix habit you know from exit statuses.

**Step 2.** Read `main.c`. It pushes 10, 20, 30, 40, 50 onto a stack of capacity 4, then pops
until the stack says it is empty.

**Step 3.** Build and run the unfinished program:

```console
$ clang -Wall -Wextra -o stack main.c stack.c
$ ./stack
push 10 -> full
push 20 -> full
push 30 -> full
push 40 -> full
push 50 -> full
pop -> empty
```

Every push fails and the pop fails because the function bodies only say `return -1`.

**Step 4.** Complete `stack_push`. Open `stack.c` in an editor (`edit stack.c` on FenrirOS, or
any editor you have) and replace the two TODO comments and the lines after them:

```text
int stack_push(struct stack *s, int value)
{
    if (s->top == STACK_CAPACITY) {
        return -1;
    }
    s->items[s->top] = value;
    s->top++;
    return 0;
}
```

**Step 5.** Complete `stack_pop` the same way:

```text
int stack_pop(struct stack *s, int *out)
{
    if (s->top == 0) {
        return -1;
    }
    s->top--;
    *out = s->items[s->top];
    return 0;
}
```

Check the order of the two lines in `stack_pop`. If you read `items[s->top]` before decreasing
`top` you would read the free slot, not the newest item.

**Step 6.** Build and run again:

```text
$ clang -Wall -Wextra -o stack main.c stack.c
$ ./stack
push 10 -> ok
push 20 -> ok
push 30 -> ok
push 40 -> ok
push 50 -> full
pop -> 40
pop -> 30
pop -> 20
pop -> 10
pop -> empty
$ ./stack > result.txt
```

The items come back in the opposite order. That is a stack.

## Your task

1. Complete the four TODO steps in `stack.c`.
2. Build `main.c` and `stack.c` into a program called `stack`.
3. Run it and save its output in `result.txt`.

## If something goes wrong

- **Every push still says `full`.** You did not replace `return -1;` in `stack_push`. The
  `(void)s;` lines can stay or go.
- **The program runs forever or prints garbage.** `stack_pop` always returns 0, so the loop in
  `main` never sees "empty". Add the `top == 0` check.
- **`result.txt` shows `pop -> 50`.** `stack_push` does not check for a full stack, so a fifth
  item was stored past the end. Add the capacity check.
- **`warning: unused parameter`** after you complete a function: harmless once you use the
  parameter.
- **`error: use of undeclared identifier`**: a typo in a name; the message shows the line.

## How to know it worked

`stack` exists and `result.txt` shows four successful pushes, one `full`, and the pops in the
opposite order. Choose Validate my work in the lab menu.

## Further reference

- A stack is the structure behind function calls (see the debugger lesson: the stack of frames
  is this idea, in memory).
- `man 3 printf`; the C standard on arrays and undefined behaviour.
