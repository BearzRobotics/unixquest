# Hints

1. Run `dksh -n report.dksh` first. The message names a line number. The real problem
   may be on that line or just above it.
2. Read the first code line of the file: `var n = int(args[0]`. Count the parentheses.
3. Fix it, run `dksh -n report.dksh` again. A different message appears: an
   undefined name. Compare the names used in the last lines with the names the script
   made with `var`.
4. When `dksh -n` is quiet, run `dksh report.dksh 3`. It prints too little. A range
   `1..n` stops *before* `n`. Use `1..n + 1`.
5. There are two loops with ranges: one adds up, one makes the squares. Fix both.
6. To see the loop, add `printErr("i=${i}\n")` as the first thing inside it, run again,
   and delete the line when you understand.
7. Finish with `dksh report.dksh 3`, `dksh report.dksh 1` and `dksh report.dksh 10`.
