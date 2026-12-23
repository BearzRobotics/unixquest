#ifndef TABLE_H
#define TABLE_H

#define TABLE_BUCKETS 8

struct entry {
    char *key;             /* a copy of the key, on the heap */
    int value;
    struct entry *next;    /* next entry in the same bucket */
};

struct table {
    struct entry *buckets[TABLE_BUCKETS];
    int count;             /* number of distinct keys */
};

void table_init(struct table *t);

/* The bucket (0 .. TABLE_BUCKETS-1) for a key: the "djb2" hash.
     h = 5381;  for each character c of the key:  h = h * 33 + c;
   Use an unsigned int for h (it wraps on overflow), and return h % TABLE_BUCKETS. */
unsigned int table_hash(const char *key);

/* Set key to value. If the key exists, change its value; otherwise add a new
   entry at the front of its bucket. Returns 0, or -1 if memory ran out. */
int table_put(struct table *t, const char *key, int value);

/* Look the key up. Returns 0 and stores the value in *out, or -1 if absent. */
int table_get(const struct table *t, const char *key, int *out);

/* Free everything and leave the table empty. */
void table_free(struct table *t);

#endif
