# Solution

In the disposable lab only:

```console
$ clang -o hello-dyn hello.c
$ clang -static -o hello-static hello.c
$ readelf -d hello-dyn | awk '/NEEDED/ { n++ } END { print n + 0 }' > needed-dyn.txt
$ readelf -d hello-static | awk '/NEEDED/ { n++ } END { print n + 0 }' > needed-static.txt
$ echo static > bigger.txt
$ ./hello-dyn > both.txt
$ ./hello-static >> both.txt
$ cat needed-dyn.txt needed-static.txt bigger.txt both.txt
1
0
static
linked!
linked!
```

`ls -l hello-dyn hello-static` shows why `bigger.txt` says `static`: the static file contains the
library code it needs.
