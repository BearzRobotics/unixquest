# Hints

Hints 1 to 5 are for `countdown.dksh`; hints 6 to 12 are for `sizes.dksh`.

1. Check the count first:
   ```dksh
   if (len(args) != 1) {
     printErr("usage: countdown N\n")
     exit(2)
   }
   ```
2. `var n = int(args[0])` makes a number.
3. Use this:
   ```dksh
   while (n > 0) {
     ...
   }
   ```
   Repeats while the number is above zero.
4. Inside the loop, print `n` and then take one away: `n -= 1`.
5. After the loop, `print("liftoff\n")`. For 0 the loop does not run at all, which is
   right.
6. For `sizes.dksh`, do the same argument check, with `usage: sizes DIR`.
7. Use this:
   ```dksh
   if (!isDir(dir)) {
     print("${dir}: not a folder\n")
     exit(1)
   }
   ```
8. `var total = 0` and `var count = 0` before the loop.
9. Use this:
   ```dksh
   for (name in file.list(dir)) {
     ...
   }
   ```
   Inside, `var p = path.join(dir, name)`.
10. Use this:
    ```dksh
    if (path.type(p) != "file") {
      continue
    }
    ```
    That skips folders.
11. `var size = path.stat(p).size`, print `"${name}: ${size}\n"`, then `total += size` and
    `count += 1`.
12. After the loop: `print("total: ${total} bytes in ${count} files\n")`.
