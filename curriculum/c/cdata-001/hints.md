# Hints

1. `stack_push` has two jobs: refuse when `s->top == STACK_CAPACITY`, otherwise store at `s->items[s->top]` and add one to `s->top`.
2. `stack_pop` has two jobs: refuse when `s->top == 0`, otherwise subtract one from `s->top` and then read `s->items[s->top]`.
3. A function must `return 0;` on success and `return -1;` when it refuses.
4. Compile both files together: `clang -Wall -Wextra -o stack main.c stack.c`, then `./stack`.
5. The expected output has `push 50 -> full` and then the pops 40, 30, 20, 10 in that order.
