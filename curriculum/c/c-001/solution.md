# Solution

In the disposable lab only:

```console
$ clang -o hello hello.c
$ ./hello > first.txt
$ sed -i 's/world/musl/' hello.c
$ clang -o hello hello.c
$ ./hello > second.txt
$ cat first.txt second.txt
Hello, world!
Hello, musl!
```

You can change the file with any editor instead of `sed`; the checker only looks at the
resulting text. If you edit by hand, keep the other lines exactly as they were, including the
four spaces before `printf` and `return`.
