# Hints

1. `push_front`: `malloc`, set `value`, `n->next = l->head;`, `l->head = n;`, `l->count++`.
2. `append`: if `l->head == NULL` the new node is the head; otherwise walk `last` until `last->next == NULL`, then `last->next = n`.
3. `remove`: keep `struct node **link = &l->head;` and move it with `link = &(*link)->next;`. When `(*link)->value == value`, do
   ```c
   dead = *link;
   *link = dead->next;
   free(dead);
   ```
4. `reverse`: three pointers `prev`, `cur`, `next`. Loop; at the end `l->head = prev`.
5. `free`: take `next = cur->next` before `free(cur)`.
