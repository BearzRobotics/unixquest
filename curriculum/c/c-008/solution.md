# Solution

`mystr.c`:

```text
#include "mystr.h"

int str_length(const char *s)
{
    int n = 0;
    while (s[n] != '\0') {
        n++;
    }
    return n;
}

void str_copy(char *dst, const char *src)
{
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

void str_reverse(char *s)
{
    int i = 0;
    int j = str_length(s) - 1;
    while (i < j) {
        char tmp = s[i];
        s[i] = s[j];
        s[j] = tmp;
        i++;
        j--;
    }
}

void str_upper(char *s)
{
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = s[i] - ('a' - 'A');
        }
    }
}
```

Then in the disposable lab:

```text
$ clang -Wall -Wextra -o mystr main.c mystr.c
$ ./mystr > result.txt
$ cat result.txt
length=9
empty=0
copy=unixquest
reversed=tseuqxinu
original=unixquest
upper=UNIXQUEST
mixed=A-B_C 9Z
```
