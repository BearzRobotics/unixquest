#include <stdio.h>
#include "mystr.h"

int main(void)
{
    char word[32] = "unixquest";
    char copy[32] = "";

    printf("length=%d\n", str_length(word));
    printf("empty=%d\n", str_length(""));

    str_copy(copy, word);
    printf("copy=%s\n", copy);

    str_reverse(copy);
    printf("reversed=%s\n", copy);
    printf("original=%s\n", word);

    str_upper(word);
    printf("upper=%s\n", word);

    char mixed[] = "a-b_c 9z";
    str_upper(mixed);
    printf("mixed=%s\n", mixed);
    return 0;
}
