# Hints

1. Run `cat service.log` and notice which lines contain the word ERROR.
2. `grep ERROR service.log` prints just those lines. Run it first and check
   the output before saving anything.
3. Add `> errors.txt` to the end of the same command to save the output.
4. `grep -c ERROR service.log` prints a count. Send it to count.txt with `>`.
   `grep ERROR service.log | wc -l > count.txt` is another way.
5. Run `cat errors.txt count.txt`. You should see three log lines and then the
   number 3.
