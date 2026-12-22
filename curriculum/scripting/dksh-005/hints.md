# Hints

**countdown.dksh**

1. Check the count first: `if (len(args) != 1) { printErr("usage: countdown N\n"); exit(2) }`.
2. `var n = int(args[0])` makes a number.
3. `while (n > 0) { ... }` repeats while the number is above zero.
4. Inside the loop, print `n` and then take one away: `n -= 1`.
5. After the loop, `print("liftoff\n")`. For 0 the loop does not run at all, which is
   right.

**sizes.dksh**

1. Same argument check, with `usage: sizes DIR`.
2. `if (!isDir(dir)) { print("${dir}: not a folder\n"); exit(1) }`.
3. `var total = 0` and `var count = 0` before the loop.
4. `for (name in file.list(dir)) { ... }`; inside, `var p = path.join(dir, name)`.
5. `if (path.type(p) != "file") { continue }` skips folders.
6. `var size = path.stat(p).size`, print `"${name}: ${size}\n"`, then `total += size` and
   `count += 1`.
7. After the loop: `print("total: ${total} bytes in ${count} files\n")`.
