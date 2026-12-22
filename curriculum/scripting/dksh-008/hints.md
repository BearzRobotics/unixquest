# Hints

1. Check the argument count first and `exit(2)`. Do this *before* the `try`, because
   in that case no "end of report" line is wanted.
2. Keep the final status in a variable such as `var code = 0`.
3. Outline:
   `try { ...read and add up the lines...; print the sum and skipped lines }`
   `catch (e: FileError) { print "cannot read" ; code = 1 }`
   `finally { print "end of report" }` and then `exit(code)` after it.
4. Inside the loop: `n += 1`, `var row = text.trim(line)`, `if (row == "") { continue }`.
5. Around only the conversion: `try { sum += int(row) } catch (e) { print("line ${n}: not a number\n"); skipped += 1 }`.
6. `file.lines(...)` raises the `FileError` when the loop starts, so the loop must be
   inside the outer `try`.
7. Test: `dksh sumfile.dksh clean.txt`, `... numbers.txt`, `... nope.txt`, `... .`.
