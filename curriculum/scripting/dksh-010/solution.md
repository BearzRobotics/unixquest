# Solution

In the disposable lab only. The three fixes are a missing `)` on the `var n` line, the
name `totl` that should be `total`, and the two ranges that need `+ 1`. One way to
make them with `sed`:

```console
$ sed -i 's/int(args\[0\]$/int(args[0])/; s/1\.\.n)/1..n + 1)/; s/totl/total/' report.dksh
$ dksh -n report.dksh
$ dksh report.dksh 3
sum: 6
squares: 1 4 9
$ dksh report.dksh 10
sum: 55
squares: 1 4 9 16 25 36 49 64 81 100
```

Or open `nano report.dksh`, and the file should end up like this (the three comment
lines at the top do not matter):

```text
var n = int(args[0])
var total = 0
for (i in 1..n + 1) {
  total += i
}
var squares = []
for (i in 1..n + 1) {
  list.push(squares, i * i)
}
print("sum: ${total}\n")
print("squares: ${text.join(squares, " ")}\n")
```

The trainer checks the syntax and runs the script with four values of N. It does not
care how you made the changes.
