#include <stdio.h>

/* TODO 1: tell the compiler that these exist in other files.
   - the variable  total  (an int, defined in util.c)
   - the function  bump   (takes nothing, returns nothing, defined in util.c)
   - the function  add    (takes two ints, returns an int, defined in add.s)
   Write declarations here: no function bodies. */

int main(void)
{
    bump();
    bump();
    bump();
    printf("total=%d\n", total);
    printf("sum=%d\n", add(2, 3));
    return 0;
}
