# Solution

In the disposable lab only:

```console
$ make
clang -c main.c
clang -c calc.c
clang -o calc main.o calc.o
$ make > noop.txt
$ touch calc.c
$ make -n > plan.txt
$ make -s run > result.txt
$ make clean
rm -f calc main.o calc.o
$ cat noop.txt plan.txt result.txt
make: 'calc' is up to date.
clang -c calc.c
clang -o calc main.o calc.o
5
12
```

`make -s run` rebuilds the changed object file first (because you touched `calc.c`) and then
runs the program, printing only the program's own lines.
