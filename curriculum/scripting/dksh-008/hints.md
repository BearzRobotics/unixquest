# Hints

1. Check the argument count first and `exit(2)`. Do this *before* the `try`, because
   in that case no "end of report" line is wanted.
2. Keep the final status in a variable such as `var code = 0`.
3. Outline:
   ```dksh
   try {
     # read and add up the lines
     # print the sum and the skipped lines
   } catch (e: FileError) {
     print "cannot read"
     code = 1
   } finally {
     print "end of report"
   }
   exit(code)
   ```
4. Inside the loop, start with `n += 1` and `var row = text.trim(line)`. Then skip blank lines:
   ```dksh
   if (row == "") {
     continue
   }
   ```
5. Around only the conversion:
   ```dksh
   try {
     sum += int(row)
   } catch (e) {
     print("line ${n}: not a number\n")
     skipped += 1
   }
   ```
6. `file.lines(...)` raises the `FileError` when the loop starts, so the loop must be
   inside the outer `try`.
7. Test: `dksh sumfile.dksh clean.txt`, `... numbers.txt`, `... nope.txt`, `... .`.
