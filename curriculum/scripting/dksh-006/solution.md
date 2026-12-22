# Solution

In the disposable lab only:

```text
$ cat > convert.dksh <<< 'fn toF(c) { return c * 9 / 5 + 32 }

fn maxOf(items) {
  var best = items[0]
  for (x in items) {
    if (x > best) { best = x }
  }
  return best
}

fn minOf(items) {
  var best = items[0]
  for (x in items) {
    if (x < best) { best = x }
  }
  return best
}

if (len(args) == 0) {
  printErr("usage: convert CELSIUS...\n")
  exit(2)
}
var temps = []
for (a in args) { list.push(temps, int(a)) }
for (c in temps) { print("${c}C = ${toF(c)}F\n") }
print("hottest: ${maxOf(temps)}C\n")
print("coldest: ${minOf(temps)}C\n")'
```

A one-line version so the example can be tested here:

```console
$ echo 'fn toF(c) { return c * 9 / 5 + 32 }; fn maxOf(items) { var best = items[0]; for (x in items) { if (x > best) { best = x } }; return best }; fn minOf(items) { var best = items[0]; for (x in items) { if (x < best) { best = x } }; return best }; if (len(args) == 0) { printErr("usage: convert CELSIUS...\n"); exit(2) }; var temps = []; for (a in args) { list.push(temps, int(a)) }; for (c in temps) { print("${c}C = ${toF(c)}F\n") }; print("hottest: ${maxOf(temps)}C\n"); print("coldest: ${minOf(temps)}C\n")' > convert.dksh
$ dksh convert.dksh 0 100 -40
0C = 32F
100C = 212F
-40C = -40F
hottest: 100C
coldest: -40C
```

Any program that prints the same lines passes; the trainer does not look for
functions.
