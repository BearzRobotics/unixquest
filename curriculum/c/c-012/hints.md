# Hints

1. Declare `FILE *in = fopen(argv[1], "r");` and test `in == NULL` straight away.
2. Use this:
   ```c
   while (fgets(line, sizeof line, in) != NULL) {
     ...
   }
   ```
   That reads every line.
3. `sscanf(line, "%31s %d", name, &score) != 2` means the line is not a score: `continue`.
4. Keep `best` (the highest score) and `best_name` (copy with `strcpy` when you find a higher one).
5. After the loop: `fclose(in);`, print the four lines, then `fopen("best.txt", "w")`, `fprintf(out, "%s\n", best_name)`, `fclose(out)`.
6. `./report scores.txt > result.txt` and `./report nope.txt 2> error.txt || true`.
