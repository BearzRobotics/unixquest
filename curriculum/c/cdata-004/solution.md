# Solution

`table.c`:

```text
#include <stdlib.h>
#include <string.h>
#include "table.h"

void table_init(struct table *t)
{
    for (int i = 0; i < TABLE_BUCKETS; i++) {
        t->buckets[i] = NULL;
    }
    t->count = 0;
}

unsigned int table_hash(const char *key)
{
    unsigned int h = 5381;
    for (const unsigned char *p = (const unsigned char *)key; *p != '\0'; p++) {
        h = h * 33 + *p;
    }
    return h % TABLE_BUCKETS;
}

int table_put(struct table *t, const char *key, int value)
{
    unsigned int b = table_hash(key);
    for (struct entry *e = t->buckets[b]; e != NULL; e = e->next) {
        if (strcmp(e->key, key) == 0) {
            e->value = value;
            return 0;
        }
    }
    struct entry *e = malloc(sizeof *e);
    if (e == NULL) {
        return -1;
    }
    e->key = malloc(strlen(key) + 1);
    if (e->key == NULL) {
        free(e);
        return -1;
    }
    strcpy(e->key, key);
    e->value = value;
    e->next = t->buckets[b];
    t->buckets[b] = e;
    t->count++;
    return 0;
}

int table_get(const struct table *t, const char *key, int *out)
{
    for (const struct entry *e = t->buckets[table_hash(key)]; e != NULL; e = e->next) {
        if (strcmp(e->key, key) == 0) {
            *out = e->value;
            return 0;
        }
    }
    return -1;
}

void table_free(struct table *t)
{
    for (int i = 0; i < TABLE_BUCKETS; i++) {
        struct entry *e = t->buckets[i];
        while (e != NULL) {
            struct entry *next = e->next;
            free(e->key);
            free(e);
            e = next;
        }
        t->buckets[i] = NULL;
    }
    t->count = 0;
}
```

```text
$ clang -Wall -Wextra -o table main.c table.c
$ ./table > result.txt
```
