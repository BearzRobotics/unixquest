# Hints

1. `grep WORD FILE` prints the lines of FILE that contain WORD. It is
   case-sensitive unless you add `-i`.
2. For the urgent lines: `grep -i urgent todo.txt > urgent.txt`.
3. `grep -v WORD FILE` prints the lines that do **not** contain WORD.
4. `grep -c WORD FILE` prints how many lines match instead of the lines.
5. `grep -r WORD FOLDER` searches every file under FOLDER. Add `-l` to print
   only the names of the files. Order is not guaranteed, so pipe it into `sort`:
   `grep -rl garlic notes | sort > garlic-files.txt`.
