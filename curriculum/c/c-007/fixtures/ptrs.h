#ifndef PTRS_H
#define PTRS_H

/* Exchange the two ints that a and b point to. */
void swap(int *a, int *b);

/* Add up the n ints starting at items. */
int sum(const int *items, int n);

/* Return a pointer to the largest of the n ints starting at items (n >= 1). */
int *largest(int *items, int n);

#endif
