# Solution

`vec.c`:

```text
#include <stdlib.h>
#include "vec.h"

void vec_init(struct vec *v)
{
    v->data = NULL;
    v->len = 0;
    v->cap = 0;
}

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

int vec_get(const struct vec *v, int i)
{
    return v->data[i];
}

void vec_free(struct vec *v)
{
    free(v->data);
    v->data = NULL;
    v->len = 0;
    v->cap = 0;
}
```

```text
$ clang -Wall -Wextra -o vec main.c vec.c
$ ./vec > result.txt
```
