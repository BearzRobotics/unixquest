# Hints

1. Check `len(args) != 2` first and `exit(2)` after `printErr(...)`.
2. `capture(grep -c -F -- $word $target)` runs grep and never stops the script. The variables are passed as single arguments.
3. `r.status` is 0 or 1 when grep answered, and 2 when it could not read the file.
4. `r.out` is the count without its final newline. Print `r.out + "\n"`.
5. Add `2> /dev/null` inside the capture if you do not want grep's own complaint, or just ignore `r.err`.
