# Solution

`mycat.c`:

```text
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    char buf[4096];
    ssize_t n;

    if (argc != 2) {
        static const char usage[] = "usage: mycat FILE\n";
        write(2, usage, sizeof usage - 1);
        return 2;
    }
    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        write(2, "mycat: cannot open ", 19);
        write(2, argv[1], strlen(argv[1]));
        write(2, "\n", 1);
        return 1;
    }
    while ((n = read(fd, buf, sizeof buf)) > 0) {
        if (write(1, buf, (size_t)n) != n) {
            return 1;
        }
    }
    close(fd);
    return n < 0 ? 1 : 0;
}
```

In the disposable lab:

```text
$ clang -Wall -Wextra -o mycat mycat.c
$ ./mycat tiny.txt > result.txt
$ ./mycat nope.txt 2> error.txt || true
```
