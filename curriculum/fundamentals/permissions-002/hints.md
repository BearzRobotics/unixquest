# Hints

1. `ls -l` shows the current modes. Compare each with its objective.
2. Work out each target as three digits: owner, group, others. For example
   0640 is owner 6 (read+write), group 4 (read), others 0.
3. `chmod 755 run.sh` and `chmod a+x run.sh` have the same effect on a 0644
   file. Pick one style per file.
4. Symbolic route: `chmod o-w shared.txt`, `chmod go-r private.key`,
   `chmod o-r report.txt`.
5. Finish with `ls -l` and check all four against the objectives.
