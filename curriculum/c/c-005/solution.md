# Solution

In the disposable lab only:

```console
$ clang -o hello -Wl,-Map=hello.map hello.c
$ clang -static -o hello-static -Wl,-Map=static.map hello.c
$ echo .text > section.txt
$ grep -q printf static.map && echo yes > has-printf.txt
$ size hello > sizes.txt
$ cat section.txt has-printf.txt
.text
yes
```

The section holding `main` is `.text`, where all machine code goes. Writing it with `echo` is
fine once you have read it in the map.
