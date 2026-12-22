# Solution

In the disposable lab only. Written over several lines:

```text
$ cat > countdown.dksh <<< 'if (len(args) != 1) {
  printErr("usage: countdown N\n")
  exit(2)
}
var n = int(args[0])
while (n > 0) {
  print("${n}\n")
  n -= 1
}
print("liftoff\n")'
$ cat > sizes.dksh <<< 'if (len(args) != 1) {
  printErr("usage: sizes DIR\n")
  exit(2)
}
var dir = args[0]
if (!isDir(dir)) {
  print("${dir}: not a folder\n")
  exit(1)
}
var total = 0
var count = 0
for (name in file.list(dir)) {
  var p = path.join(dir, name)
  if (path.type(p) != "file") { continue }
  var size = path.stat(p).size
  print("${name}: ${size}\n")
  total += size
  count += 1
}
print("total: ${total} bytes in ${count} files\n")'
```

The same scripts as one-liners, so that they can be tested here:

```console
$ echo 'if (len(args) != 1) { printErr("usage: countdown N\n"); exit(2) }; var n = int(args[0]); while (n > 0) { print("${n}\n"); n -= 1 }; print("liftoff\n")' > countdown.dksh
$ echo 'if (len(args) != 1) { printErr("usage: sizes DIR\n"); exit(2) }; var dir = args[0]; if (!isDir(dir)) { print("${dir}: not a folder\n"); exit(1) }; var total = 0; var count = 0; for (name in file.list(dir)) { var p = path.join(dir, name); if (path.type(p) != "file") { continue }; var size = path.stat(p).size; print("${name}: ${size}\n"); total += size; count += 1 }; print("total: ${total} bytes in ${count} files\n")' > sizes.dksh
$ dksh countdown.dksh 3
3
2
1
liftoff
$ dksh sizes.dksh data
.hidden: 7
a.txt: 5
b.log: 3
c.empty: 0
total: 15 bytes in 4 files
$ dksh sizes.dksh none
total: 0 bytes in 0 files
```

Other correct versions exist, for example a `for (i in 0..n)` loop that prints
`n - i`. The trainer only compares what each script prints and its status.
