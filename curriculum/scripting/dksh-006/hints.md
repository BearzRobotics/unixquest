# Hints

1. First, the empty case:
   ```dksh
   if (len(args) == 0) {
     printErr("usage: convert CELSIUS...\n")
     exit(2)
   }
   ```
2. Use this:
   ```dksh
   fn toF(c) {
     return c * 9 / 5 + 32
   }
   ```
   Try it: `print("${toF(100)}\n")` should show 212.
3. Convert the arguments once: `var temps = []`, then:
   ```dksh
   for (a in args) {
     list.push(temps, int(a))
   }
   ```
4. Print one line per temperature:
   ```dksh
   for (c in temps) {
     print("${c}C = ${toF(c)}F\n")
   }
   ```
5. `maxOf(items)` starts with `var best = items[0]`, loops over `items`, and replaces `best` when it finds
   something bigger. `minOf` does the same with `<`.
6. End with `print("hottest: ${maxOf(temps)}C\n")` and the matching `coldest` line.
7. Test: `dksh convert.dksh 20`, `dksh convert.dksh 0 100 -40`, `dksh convert.dksh 37 21 -7`.
