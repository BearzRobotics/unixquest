# Solution

Add to `main.c` at the TODO:

```text
extern int total;
void bump(void);
int add(int, int);
```

```text
$ clang -o prog main.c util.c add.s
$ ./prog > result.txt
$ clang -c util.c
$ nm --defined-only -g util.o | awk '{ print $3 }' | sort > exported.txt
```
