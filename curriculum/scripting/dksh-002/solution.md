# Solution

In the disposable lab only. This writes the script over several lines. A single-quoted
string may run over several lines and keeps every character as it is, so the `\n`
stays a backslash and an `n` in the file, which is what DKSH expects (a script cannot
contain a single quote inside this form):

```text
cat > shout.dksh <<< 'var opts = cli.parse({"upper": {"type": "bool", "short": "u"}, "prefix": {"type": "string", "short": "p", "default": ""}}, {"about": "Prints its words."})
var line = text.join(opts.args, " ")
if (opts.upper) {
  line = text.upper(line)
}
print("${opts.prefix}${line}\n")'
```

```console
$ dksh shout.dksh hello world
hello world
$ dksh shout.dksh -u hello world
HELLO WORLD
$ dksh shout.dksh -u -p 'Log: ' disk full
Log: DISK FULL
$ dksh shout.dksh --prefix=note: a b
note:a b
```

An unknown option and a missing value are both refused by `cli.parse`, which is why
the script itself needs no code for them. The trainer does not read your code. It
runs the script with the argument lists from the task and compares the output and
exit status.
