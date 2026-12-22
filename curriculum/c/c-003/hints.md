# Hints

1. Compile each source file alone with `-c`: `clang -c calc.c` then `clang -c main.c`. This makes `calc.o` and `main.o`.
2. Link both: `clang -o calc main.o calc.o`. Then `./calc > result.txt`.
3. `nm calc.o` lists symbols; `T` means defined there. `nm -g --defined-only calc.o` shows only the defined global ones.
4. The name is the last column: `awk '{print $NF}'`. Add `| sort > defined.txt`.
5. For what `main.o` needs: `nm -u main.o | awk '{print $NF}' | sort > needed.txt`.
