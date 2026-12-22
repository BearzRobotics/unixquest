# Solution

`stack.c` in full (any code with the same behaviour is accepted):

```text
#include "stack.h"

void stack_init(struct stack *s)
{
    s->top = 0;
}

int stack_push(struct stack *s, int value)
{
    if (s->top == STACK_CAPACITY) {
        return -1;
    }
    s->items[s->top] = value;
    s->top++;
    return 0;
}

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

Then, in the disposable lab:

```text
$ clang -Wall -Wextra -o stack main.c stack.c
$ ./stack > result.txt
$ cat result.txt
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
```
