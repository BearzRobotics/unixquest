# Hints

1. Start with the first column: `cut -d' ' -f1 access.log`. The quotes around the space matter.
2. Add `| sort -u` for each address once, then `> visitors.txt`.
3. For the busiest address, count first: `... | sort | uniq -c | sort -rn`. Look at the result.
4. Then keep the top line with `| head -n 1` and remove the count with
   `| sed 's/^ *[0-9]* //'`.
5. For the 404 lines: `grep ' 404$' access.log | tee errors.txt`. The lines print and are saved.
6. For the pages: `grep ' 200$' access.log | cut -d' ' -f3 | sort -u > pages.txt`.
7. For `hosts.txt`: `cut -d' ' -f1 access.log | sort -u | xargs -n 1 echo host: > hosts.txt`.
8. Check every file with `cat`.
