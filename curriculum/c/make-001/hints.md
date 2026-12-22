# Hints

1. `make` alone builds the first target. Run it twice; the second run prints the "up to date" line. Save it with `make > noop.txt`.
2. `touch calc.c` makes `calc.c` newer than `calc.o`. Then `make -n > plan.txt` saves the plan without running it.
3. `make -s run > result.txt` runs the program through the `run` target. The program must exist first, and `run` builds it if needed.
4. `make clean` removes the built files. Do it last, after you saved the text files.
5. If a file you need is already gone, run `make` to build it again.
