# Hints

1. The compile command has the shape `clang -o PROGRAM SOURCE`. Here the program is `hello` and the source is `hello.c`.
2. `./hello > first.txt` runs the program and puts what it prints in a file.
3. `sed -i 's/world/musl/' hello.c` changes the word in the file. Look at the file with `cat hello.c` afterwards.
4. Compile again with the same command as before; the old `hello` is replaced. Then `./hello > second.txt`.
5. If validation says the program is missing, check that you used `-o hello` and not another name.
