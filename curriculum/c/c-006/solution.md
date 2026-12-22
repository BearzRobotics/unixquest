# Solution

In the disposable lab only:

```console
$ clang -g -O0 -o counter counter.c
$ gdb -batch -ex 'break counter.c:14' -ex run -ex 'print answer' ./counter 2>&1 | grep '^\$1' | cut -d' ' -f3 > answer.txt
$ gdb -batch -ex 'break fact if n == 1' -ex run -ex bt ./counter 2>&1 | grep -c '^#' > depth.txt
$ cat answer.txt depth.txt
120
6
```

With lldb: `lldb -b -o 'b counter.c:14' -o run -o 'p answer' ./counter`, and for the backtrace
`-o 'breakpoint set -n fact -c n==1' -o run -o bt`, counting the `frame #` lines down to `main`.
Writing the numbers with `echo` once you have seen them is also accepted.
