# Solution

`report.c`:

```text
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
    char line[128];
    char name[32];
    char best_name[32] = "";
    int score;
    int count = 0;
    int total = 0;
    int best = -1;

    if (argc != 2) {
        fprintf(stderr, "usage: report FILE\n");
        return 2;
    }
    FILE *in = fopen(argv[1], "r");
    if (in == NULL) {
        fprintf(stderr, "report: cannot open %s\n", argv[1]);
        return 1;
    }
    while (fgets(line, sizeof line, in) != NULL) {
        if (sscanf(line, "%31s %d", name, &score) != 2) {
            continue;
        }
        count++;
        total += score;
        if (score > best) {
            best = score;
            strcpy(best_name, name);
        }
    }
    fclose(in);

    if (count == 0) {
        fprintf(stderr, "report: no scores in %s\n", argv[1]);
        return 1;
    }
    printf("count=%d\n", count);
    printf("total=%d\n", total);
    printf("best=%s %d\n", best_name, best);
    printf("average=%d\n", total / count);

    FILE *out = fopen("best.txt", "w");
    if (out == NULL) {
        return 1;
    }
    fprintf(out, "%s\n", best_name);
    fclose(out);
    return 0;
}
```

```text
$ clang -Wall -Wextra -o report report.c
$ ./report scores.txt > result.txt
$ ./report nope.txt 2> error.txt || true
```
