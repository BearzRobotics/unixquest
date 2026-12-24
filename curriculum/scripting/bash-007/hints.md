# Hints

1. Check `[ "$#" -gt 1 ]` first, with the usage message on standard error and `exit 2`.
2. `source=/dev/stdin`. With one argument, `source=$1`, and `if [ ! -f "$source" ]` print
   `"$source: not a file"` and `exit 1`.
3. Start `count=0`, `total=0`, `best_name=""`, `best_score=0` before the loop.
4. Use this:
   ```bash
   while IFS= read -r line || [ -n "$line" ]; do
     ...
   done < "$source"
   ```
5. Trim: `read -r row <<< "$line"`. Skip with:
   ```bash
   if [ -z "$row" ] || [[ $row == \#* ]]; then
     continue
   fi
   ```
6. Split: `IFS=, read -r name score <<< "$row"`, then trim each with `read -r name <<< "$name"`.
7. Best:
   ```bash
   if [ "$count" -eq 1 ] || [ "$score" -gt "$best_score" ]; then
     ...
   fi
   ```
8. After the loop: if `count` is 0 print `no scores` and `exit 1`; otherwise print the three
   summary lines. The average is `$((total / count))`.
