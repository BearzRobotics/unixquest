# Solution

`tally.dksh`:

```text
if (len(args) != 2) {
    printErr("usage: tally WORD FILE\n")
    exit(2)
}
var word = args[0]
var target = args[1]
var r = capture(grep -c -F -- $word $target)
if (r.status > 1) {
    print("cannot read ${target}\n")
    exit(3)
}
print(r.out + "\n")
```

`grep -c` exits 1 when the count is 0, so a plain `grep` line would stop the script.
`capture()` keeps the output and the status, and the script decides: status 2 is a real error.
