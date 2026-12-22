# Solution

In the disposable lab only:

```console
$ clang -c calc.c
$ clang -c main.c
$ clang -o calc main.o calc.o
$ ./calc > result.txt
$ nm -g --defined-only calc.o | awk '{print $NF}' | sort > defined.txt
$ nm -u main.o | awk '{print $NF}' | sort > needed.txt
$ cat result.txt defined.txt needed.txt
5
12
add
triple
add
printf
triple
```

`nm --undefined-only main.o` is the long form of `nm -u main.o`. Any way of getting the same
names into the files is correct. The names come out without a suffix on musl; if your system
adds one (for example `printf@GLIBC_2.2.5`), remove it with `sed 's/@.*//'`.
