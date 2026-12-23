# A hash table

## What you will learn

- What a **hash table** is: a fast map from keys (here words) to values.
- What a **hash function** does: turns a key into a small number, a bucket.
- What a **collision** is and how **chaining** (a linked list per bucket) solves it.
- How to copy a string onto the heap so the table owns it, and how to free everything.

## Before you start

Finish "A linked list" and "Strings: arrays of characters". Every bucket is a list.

## Words you will meet

- **Hash table** (or hash map, dictionary): stores key-value pairs and finds a key in about
  constant time, however many pairs there are.
- **Key** and **value**: you look things up by key and get the value.
- **Hash function**: a function that turns any key into a number. The same key always gives
  the same number.
- **Bucket**: one slot of the table's array. The key's hash picks its bucket.
- **Collision**: two different keys with the same bucket.
- **Chaining**: each bucket holds a linked list of the entries that landed there.
- **djb2**: a simple, old string hash by Daniel J. Bernstein: start at 5381, then multiply by 33
  and add each character.
- **Load factor**: entries divided by buckets. The higher it is, the longer the chains.
- **Own** (a pointer): be the one responsible for freeing it. The table copies each key, so the
  caller may reuse or free theirs.

## Background

Searching a list for a key means looking at every entry: O(n). A hash table makes a number
from the key and jumps straight to the right bucket:

```text
   key "apple"  --hash-->  7           table.buckets[ 0..7 ]
                                    +---+
                                 0  | . |
                                 1  | . |
                                 2  | . |
                                 3  | *-+--> [date  13] --> [fig 17] --> NULL     (collision)
                                 4  | . |
                                 5  | . |
                                 6  | . |
                                 7  | *-+--> [mango 11] --> [apple 10] --> NULL   (collision)
                                    +---+
                                      each entry: key (a heap copy), value, next
```

`apple` and `mango` have the same bucket, 7. That is not an error: they share a chain. To find
`apple`, go to bucket 7 and compare keys with `strcmp` along the chain. With 8 buckets and a
decent hash, chains stay short.

The djb2 hash in code (unsigned arithmetic wraps around, which is what we want):

```text
   unsigned int h = 5381;
   for each character c:  h = h * 33 + c;
   bucket = h % 8;
```

For `"fig"` that is: `5381*33+'f'`, then `*33+'i'`, then `*33+'g'`, then `% 8`, which gives 3. (You do
not need to work it by hand; the program prints the buckets, and `date` and `fig` should both be 3.)

Two ownership rules:
1. The table **copies** every key onto the heap, so it does not depend on the caller's string.
2. `table_free` must free **both** the key copy and the entry, for every entry.

Real tables also grow when they get crowded (rehashing). This one has a fixed number of
buckets to keep the lesson short.

## Walkthrough

**Step 1.** Read `table.h`, `table.c` and `main.c`. `main` stores six words, updates one, prints
the buckets of two pairs that collide, looks four keys up and frees the table.

**Step 2.** Build the unfinished program:

```console
$ clang -Wall -Wextra -o table main.c table.c
$ ./table
count=0
bucket apple=0 mango=0
bucket date=0 fig=0
apple: not found
mango: not found
fig: not found
kiwi: not found
freed=1
```

**Step 3.** `table_hash`. Cast to `unsigned char` so that letters beyond ASCII do not turn negative:

```text
unsigned int table_hash(const char *key)
{
    unsigned int h = 5381;
    for (const unsigned char *p = (const unsigned char *)key; *p != '\0'; p++) {
        h = h * 33 + *p;
    }
    return h % TABLE_BUCKETS;
}
```

**Step 4.** `table_put`. First look for the key; only add when it is not there:

```text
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
```

`strlen(key) + 1` makes room for the terminating zero. Linking at the front of the chain is
the "push front" you wrote for the list.

**Step 5.** `table_get`:

```text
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
```

**Step 6.** `table_free`: for each bucket, free every entry's key and the entry itself, reading
`next` before the free:

```text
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

**Step 7.** Build, run, save:

```text
$ clang -Wall -Wextra -o table main.c table.c
$ ./table
count=6
bucket apple=7 mango=7
bucket date=3 fig=3
apple=10
mango=11
fig=17
kiwi: not found
freed=1
$ ./table > result.txt
```

`count=6`, not 7: the second `apple` updated the first instead of adding another.

## Your task

1. Complete the four TODO functions in `table.c`.
2. Build with `clang -Wall -Wextra` into `table`.
3. Run it and save the output in `result.txt`.

## If something goes wrong

- **`bucket apple=0 mango=0`.** `table_hash` still returns 0.
- **`count=7`.** `table_put` does not check for an existing key first.
- **`apple=3`.** The update branch is missing: it must set `e->value`.
- **The buckets differ from the lesson.** The hash must be exactly djb2: start 5381, multiply by 33,
  add the character, unsigned, then `% 8`.
- **`Segmentation fault` in `table_free`.** You read `e->next` after `free(e)`.
- **`strcpy` into `NULL`.** The key `malloc` failed or was skipped. Reserve `strlen(key) + 1` bytes.

## How to know it worked

`table` exists and `result.txt` holds the eight lines shown. Choose Validate my work in the lab menu.

## Further reference

- "djb2" hash by Daniel J. Bernstein; `man 3 strcmp`, `man 3 strlen`.
- Other designs: open addressing (no chains), growing and rehashing, better hashes.
