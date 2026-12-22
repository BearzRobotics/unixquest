# Hints

1. Run `bash -n report.sh` first. The message names a line near the end. A loop or `if`
   that was opened above was never closed.
2. Read the loops. Each `for` needs a matching `done`.
3. When `bash -n` is quiet, run `bash report.sh 3`. `sum:` shows nothing. Run
   `bash -u report.sh 3`: the message names the variable that was never set. Compare its
   spelling with the variable that is actually being added up.
4. When the sum is there, the numbers are too few. Look at the loop condition
   `i < n`: the last number is never reached. Use `i <= n`.
5. There are two loops; fix both.
6. To see a loop, add `echo "i=$i" >&2` as the first thing in it, run again, and delete the line
   when you understand.
7. Finish with `bash report.sh 3`, `bash report.sh 1` and `bash report.sh 10`.
