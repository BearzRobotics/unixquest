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
    /* TODO 1: the djb2 hash described in table.h. */
    (void)key;
    return 0;
}

int table_put(struct table *t, const char *key, int value)
{
    /* TODO 2: find the bucket with table_hash. Walk its chain with strcmp; if
       the key is there, set its value and return 0. Otherwise malloc an entry,
       malloc room for a copy of the key (strlen + 1 bytes) and strcpy it, set
       the value, link the entry in at the FRONT of the chain, count++ and
       return 0 (return -1 if a malloc fails). */
    (void)t;
    (void)key;
    (void)value;
    return -1;
}

int table_get(const struct table *t, const char *key, int *out)
{
    /* TODO 3: walk the chain of the key's bucket; on a strcmp match store
       the value in *out and return 0. Return -1 if there is no match. */
    (void)t;
    (void)key;
    (void)out;
    return -1;
}

void table_free(struct table *t)
{
    /* TODO 4: free every entry's key and every entry (read next first), set
       every bucket to NULL and count to 0. */
    (void)t;
}
