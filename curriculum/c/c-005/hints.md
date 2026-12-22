# Hints

1. The linker flag is passed through clang with `-Wl,`: `clang -o hello -Wl,-Map=hello.map hello.c`.
2. For the static build add `-static` and use another map name: `-Wl,-Map=static.map`.
3. Open `hello.map` with `less hello.map` or `grep -n main hello.map`. The name of the section is on the line at the left edge above the `main` line.
4. `grep -q printf static.map && echo yes > has-printf.txt` writes the file only when `printf` is found.
5. `size hello > sizes.txt` saves the size report.
