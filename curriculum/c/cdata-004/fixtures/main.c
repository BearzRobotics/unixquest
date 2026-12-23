#include <stdio.h>
#include "table.h"

int main(void)
{
    struct table t;
    int v;

    table_init(&t);
    table_put(&t, "apple", 3);
    table_put(&t, "banana", 5);
    table_put(&t, "cherry", 7);
    table_put(&t, "mango", 11);
    table_put(&t, "date", 13);
    table_put(&t, "fig", 17);
    table_put(&t, "apple", 10);          /* same key again: updates it */

    printf("count=%d\n", t.count);
    printf("bucket apple=%u mango=%u\n", table_hash("apple"), table_hash("mango"));
    printf("bucket date=%u fig=%u\n", table_hash("date"), table_hash("fig"));

    const char *keys[] = { "apple", "mango", "fig", "kiwi" };
    for (int i = 0; i < 4; i++) {
        if (table_get(&t, keys[i], &v) == 0) {
            printf("%s=%d\n", keys[i], v);
        } else {
            printf("%s: not found\n", keys[i]);
        }
    }

    table_free(&t);
    printf("freed=%d\n", t.count == 0 && t.buckets[7] == NULL && t.buckets[3] == NULL);
    return 0;
}
