# Hints

1. `cat inventory.txt` shows the whole file. It is twelve lines long, but the
   same commands work on files with twelve thousand.
2. `head -n 3 FILE` prints the first three lines. Send it to a file with `>`.
3. `tail -n 2 FILE` prints the last two lines.
4. `wc -l FILE` prints the line count followed by the file name. To get only the
   number, give `wc` the file as input with `<` instead:
   `wc -l < inventory.txt`.
5. For line 5, take the first five lines, then keep the last one of those:
   `head -n 5 inventory.txt | tail -n 1 > fifth.txt`.
