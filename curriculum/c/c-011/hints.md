# Hints

1. In `vec_push`, the test for "no room" is `v->len == v->cap`.
2. `int newcap = v->cap == 0 ? 2 : v->cap * 2;`
3. `int *bigger = realloc(v->data, (size_t)newcap * sizeof *bigger);` then `if (bigger == NULL) return -1;` and only then `v->data = bigger; v->cap = newcap;`.
4. Store with
   ```c
   v->data[v->len] = value;
   v->len++;
   return 0;
   ```
5. `vec_free`: `free(v->data);` then set `data` to `NULL`, `len` and `cap` to 0.
