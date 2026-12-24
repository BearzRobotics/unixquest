# Hints

1. Check the argument count first and `exit 2`, *before* the `trap`.
2. `trap 'echo "end of report"' EXIT` goes straight after that check.
3. Use this:
   ```bash
   if [ ! -f "$target" ] || [ ! -r "$target" ]; then
     echo "$target: cannot read"
     exit 1
   fi
   ```
4. Start `sum=0`, `skipped=0` and `n=0`, and loop with:
   ```bash
   while IFS= read -r line || [ -n "$line" ]; do
     ...
   done < "$target"
   ```
5. In the loop: `n=$((n + 1))`, then `read -r row <<< "$line"` trims the spaces, then
   `[ -z "$row" ] && continue` skips blanks.
6. Use this:
   ```bash
   if [[ $row =~ ^-?[0-9]+$ ]]; then
     sum=$((sum + row))
   else
     echo "line $n: not a number"
     skipped=$((skipped + 1))
   fi
   ```
7. After the loop print `sum: $sum` and `skipped: $skipped`. The trap prints the last line.
8. Test: `bash sumfile.sh clean.txt`, `... numbers.txt`, `... nope.txt`, `... .` and no arguments.
