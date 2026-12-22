#include <stdio.h>

static int fact(int n)
{
    if (n <= 1) {
        return 1;
    }
    return n * fact(n - 1);
}

int main(void)
{
    int answer = fact(5);
    printf("%d\n", answer);
    return 0;
}
