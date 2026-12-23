# Solution

`raw.c`:

```text
/* A program with no C library at all: it asks the kernel directly.
   x86-64 Linux only. */

static long syscall3(long number, long a, long b, long c)
{
    long ret;
    __asm__ volatile ("syscall"
                      : "=a"(ret)
                      : "a"(number), "D"(a), "S"(b), "d"(c)
                      : "rcx", "r11", "memory");
    return ret;
}

void _start(void)
{
    syscall3(1, 1, (long)"raw hello\n", 10);   /* write(1, "raw hello\n", 10) */
    syscall3(60, 7, 0, 0);                      /* exit(7) */
}
```

```text
$ clang -nostdlib -static -o raw raw.c
$ ./raw > out.txt || true
$ readelf -d raw | awk '/NEEDED/ { n++ } END { print n + 0 }' > needed.txt
```
