# Hints

1. The hash: `unsigned int h = 5381;` and for each character `h = h * 33 + c;`, return `h % TABLE_BUCKETS`.
2. `table_put`: search the chain first with `strcmp(e->key, key) == 0`; update `e->value` if found.
3. A new entry needs two `malloc`s: one for the struct, one for the key (`strlen(key) + 1` bytes). Copy with `strcpy`.
4. Link it in at the front: `e->next = t->buckets[b]; t->buckets[b] = e;` and `t->count++`.
5. `table_free` frees `e->key`, then `e`, for each entry; take `next` before freeing.
