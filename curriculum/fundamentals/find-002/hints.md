# Hints

1. `find project -name '*.c'` lists the C files. Add `| sort` and `> sources.txt`.
2. Files above 100 bytes: `find project -type f -size +100c | sort > big.txt`. The `c` is important.
3. `find project -type d | sort > folders.txt` lists `project` itself and every folder inside it.
4. For the log with errors: `find project -name '*.log' -exec grep -l ERROR {} + > errors.txt`.
5. The count: `find project -type f | wc -l > count.txt`.
6. Look at each result with `cat` before you validate.
