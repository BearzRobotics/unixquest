# Hints

1. Check `len(args) > 1` first: `printErr("usage: scores [FILE]\n")` and `exit(2)`.
2. `var source = "-"`. With one argument, `source = args[0]`, and `if (!isFile(source))`
   print `"${source}: not a file\n"` and `exit(1)`.
3. Start four variables at zero before the loop: `count`, `total`, `bestName` and `bestScore`.
4. Use this:
   ```dksh
   for (line in file.lines(source)) {
     var row = text.trim(line) ...
   }
   ```
5. Use this:
   ```dksh
   if (row == "" || text.startsWith(row, "#")) {
     continue
   }
   ```
   That skips blank and comment lines.
6. `var parts = text.split(row, ",")`, then trim `parts[0]` and `parts[1]`; make the score a
   number with `int(...)`.
7. For the best:
   ```dksh
   if (count == 1 || score > bestScore) {
     bestName = name
     bestScore = score
   }
   ```
8. After the loop: if `count == 0` print `no scores` and `exit(1)`; otherwise print the
   three summary lines. The average is `total / count`.
