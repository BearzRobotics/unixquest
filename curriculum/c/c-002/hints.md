# Hints

1. `clang -o sizes sizes.c`, then `./sizes > sizes.txt`.
2. In `squares.c` the loop variable is `i`. You want `i * i` where the program prints `i`.
3. One way: `sed -i 's/, i);/, i * i);/' squares.c`. Then `cat squares.c` to check it.
4. Compile and run again: `clang -o squares squares.c`, then `./squares > squares.txt`.
5. The warnings build is `clang -Wall -Wextra -o checked squares.c`. If it prints something, read the line number and fix that line.
