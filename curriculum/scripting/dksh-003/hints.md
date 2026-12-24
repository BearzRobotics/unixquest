# Hints

1. Start with the argument count:
   ```dksh
   if (len(args) != 2) {
     ...
   }
   ```
   Print the message
   with `printErr("usage: hasword WORD FILE\n")`, then `exit(2)`.
2. Give the arguments names so the rest reads clearly: `var word = args[0]` and
   `var target = args[1]`.
3. `var st = status(grep -q -F -- $word $target 2> /dev/null)` runs the search and
   stores its status.
4. `grep` ends with 0 (found), 1 (not found) or 2 (could not read the file or
   another error). Compare `st` with `==`.
5. Use `else if` for the middle case and `else` for everything else.
6. Print with `\n` at the end of each message, and call `exit(1)` or `exit(3)` in the
   branches that need those statuses. Success needs no `exit`.
7. Test each way out: `dksh hasword.dksh apple notes.txt`, `... kiwi notes.txt`,
   `... apple nope.txt`, and no arguments. Show the status with
   `print("${status(dksh hasword.dksh kiwi notes.txt)}\n")`.
