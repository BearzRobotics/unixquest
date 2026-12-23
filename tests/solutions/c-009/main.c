#include <stdio.h>

extern int total;
void bump(void);
int add(int, int);

int main(void)
{
    bump();
    bump();
    bump();
    printf("total=%d\n", total);
    printf("sum=%d\n", add(2, 3));
    return 0;
}
