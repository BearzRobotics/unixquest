# Hints

1. Three lines go at the TODO: `extern int total;`, `void bump(void);` and `int add(int, int);`.
2. Build all three files together: `clang -o prog main.c util.c add.s`, then `./prog > result.txt`.
3. `clang -c util.c` makes `util.o` without linking.
4. `nm --defined-only -g util.o | awk '{ print $3 }' | sort > exported.txt`.
