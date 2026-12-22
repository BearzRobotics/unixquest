# Hints

1. `clang -g -O0 -o counter counter.c` builds the program with debug information.
2. `cat -n counter.c` shows line numbers. You want to stop on the `printf` line (14), after `answer` was set.
3. gdb in one line: `gdb -batch -ex 'break counter.c:14' -ex run -ex 'print answer' ./counter`. The line that starts with `$1 =` has the value.
4. `echo 120 > answer.txt` is fine once you have seen the value yourself.
5. For the depth: `gdb -batch -ex 'break fact if n == 1' -ex run -ex bt ./counter 2>&1 | grep '^#'` lists the frames. Count the lines.
