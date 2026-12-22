#include <stdio.h>

int main(void)
{
    printf("char   %zu\n", sizeof(char));
    printf("short  %zu\n", sizeof(short));
    printf("int    %zu\n", sizeof(int));
    printf("long   %zu\n", sizeof(long));
    printf("double %zu\n", sizeof(double));
    printf("void*  %zu\n", sizeof(void *));
    return 0;
}
