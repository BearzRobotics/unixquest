# Solution

`ptrs.c`:

```text
#include "ptrs.h"

void swap(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

int sum(const int *items, int n)
{
    int total = 0;
    for (int i = 0; i < n; i++) {
        total += items[i];
    }
    return total;
}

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

Then, in the disposable lab:

```text
$ clang -Wall -Wextra -o ptrs main.c ptrs.c
$ ./ptrs > result.txt
$ cat result.txt
x=2 y=1
sum=17
largest=9 at index 1
v[1]=18
size=16 count=4
```
