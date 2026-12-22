# Solution

In the disposable lab only. Written over several lines (a single-quoted string may
run over several lines; the file has no single quote inside):

```text
$ cat > hasword.dksh <<< 'if (len(args) != 2) {
  printErr("usage: hasword WORD FILE\n")
  exit(2)
}
var word = args[0]
var target = args[1]
var st = status(grep -q -F -- $word $target 2> /dev/null)
if (st == 0) {
  print("found\n")
} else if (st == 1) {
  print("not found\n")
  exit(1)
} else {
  print("cannot search ${target}\n")
  exit(3)
}'
```

Try it:

```console
$ echo 'if (len(args) != 2) { printErr("usage: hasword WORD FILE\n"); exit(2) }; var word = args[0]; var target = args[1]; var st = status(grep -q -F -- $word $target 2> /dev/null); if (st == 0) { print("found\n") } else if (st == 1) { print("not found\n"); exit(1) } else { print("cannot search ${target}\n"); exit(3) }' > hasword.dksh
$ dksh hasword.dksh apple notes.txt
found
$ print("${status(dksh hasword.dksh kiwi notes.txt)}\n")
not found
1
$ print("${status(dksh hasword.dksh apple nope.txt)}\n")
cannot search nope.txt
3
$ print("${status(dksh hasword.dksh 2> /dev/null)}\n")
2
```

The trainer does not read your code. It runs the script with a list of arguments and
compares the output and the exit status exactly. Any script that behaves the same
way passes.
