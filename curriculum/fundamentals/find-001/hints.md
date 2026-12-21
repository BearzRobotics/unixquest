# Hints

1. `ls -R var` lists the whole tree, but `find` is built for this job.
2. `find var -name incident.log` prints the path of every file with exactly
   that name.
3. Several files have similar names. Only one is named exactly `incident.log`.
4. Run `cp PATH found-incident.log`, replacing PATH with the line `find`
   printed. Check the result with `cat found-incident.log`.
