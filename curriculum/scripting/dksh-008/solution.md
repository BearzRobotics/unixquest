# Solution

In the disposable lab only:

```text
$ cat > sumfile.dksh <<< 'if (len(args) != 1) {
  printErr("usage: sumfile FILE\n")
  exit(2)
}
var target = args[0]
var sum = 0
var skipped = 0
var code = 0
var n = 0
try {
  for (line in file.lines(target)) {
    n += 1
    var row = text.trim(line)
    if (row == "") { continue }
    try {
      sum += int(row)
    } catch (e) {
      print("line ${n}: not a number\n")
      skipped += 1
    }
  }
  print("sum: ${sum}\n")
  print("skipped: ${skipped}\n")
} catch (e: FileError) {
  print("${target}: cannot read\n")
  code = 1
} finally {
  print("end of report\n")
}
exit(code)'
```

A one-line version, tested here:

```console
$ echo 'if (len(args) != 1) { printErr("usage: sumfile FILE\n"); exit(2) }; var target = args[0]; var sum = 0; var skipped = 0; var code = 0; var n = 0; try { for (line in file.lines(target)) { n += 1; var row = text.trim(line); if (row == "") { continue }; try { sum += int(row) } catch (e) { print("line ${n}: not a number\n"); skipped += 1 } }; print("sum: ${sum}\n"); print("skipped: ${skipped}\n") } catch (e: FileError) { print("${target}: cannot read\n"); code = 1 } finally { print("end of report\n") }; exit(code)' > sumfile.dksh
$ dksh sumfile.dksh numbers.txt
line 3: not a number
line 6: not a number
line 8: not a number
sum: 29
skipped: 3
end of report
$ print("${status(dksh sumfile.dksh nope.txt)}\n")
nope.txt: cannot read
end of report
1
```
