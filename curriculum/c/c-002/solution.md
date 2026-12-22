# Solution

In the disposable lab only:

```console
$ clang -o sizes sizes.c
$ ./sizes > sizes.txt
$ sed -i 's/, i);/, i * i);/' squares.c
$ clang -o squares squares.c
$ ./squares > squares.txt
$ clang -Wall -Wextra -o checked squares.c
$ cat squares.txt
1
4
9
16
25
```

Any edit that makes the loop print the squares is fine, for example `printf("%d\n", i*i);` typed
in an editor. The checker looks at `squares.txt`, not at how you changed the source.
