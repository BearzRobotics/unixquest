# Finding and fixing bugs

## What you will learn

- The three kinds of problem a script can have, and how each one shows itself.
- How to read an error message: the file, line and column, and the code (`E0001`).
- How to check a script without running it (`dksh -n`), and how to ask for an
  explanation of an error code (`dksh --explain`).
- How to watch the commands a script runs (`dksh -x`).
- How to look inside a script while it runs, with `printErr`.

## Before you start

Finish "When things go wrong". You should be able to read a short script and edit a
file with `nano` (save with Ctrl-O, leave with Ctrl-X) or with `sed`.

## Words you will meet

- **Bug**: a mistake in a program.
- **Syntax error**: the interpreter cannot understand the line. Caught before the
  script runs, as in a spelling mistake in an instruction.
- **Name error**: the script uses a variable or function that was never created. Often
  a typing slip.
- **Logic error**: the script runs fine and gives the wrong answer. No message points
  at it.
- **Trace**: a log of what a program is doing, line by line.
- **Debugging**: finding and fixing bugs.

## Background

```text
syntax error ---> dksh -n shows it, without running anything
name error   ---> dksh -n shows it too, and so does running the script
logic error  ---> only the output tells you
look inside with printErr or a trace
```

Screen-reader description: syntax and name errors are found by `dksh -n` before the
script runs. A logic error is only visible in the wrong output, so you need to look at
the values while the script runs.

A good method: reproduce the problem with the smallest input, read the message, change
*one* thing, run again. Guessing in many places at once makes the real cause harder to
find.

## Walkthrough

**Step 1.** A syntax error is reported with the file, the line and the column. Here the
closing parenthesis is missing. `dksh -n` checks and does not run; its status is 2 for
an error and it prints nothing when the script is fine:

```console
$ echo 'var n = int(args[0]' > broken.dksh
$ print("${status(dksh -n broken.dksh 2> /dev/null)}\n")
2
```

Without `2> /dev/null` you would see the message. Its exact words belong to DKSH
and change between versions; read it, but do not rely on it word for word:

```text
$ dksh -n broken.dksh
error: expected ')'
 --> broken.dksh:2:1
```

Note that the line DKSH points to is sometimes the line *after* the real mistake, because it
only noticed when it reached something that did not fit. Look at the line above too.

**Step 2.** A name error. `dksh -n` finds this one without running anything, and prints
a code:

```text
cat > typo.dksh <<< 'var count = 1
print("${cont}\n")'
```

```console
$ print("${status(dksh -n typo.dksh 2> /dev/null)}\n")
2
```

```text
$ dksh -n typo.dksh
error[E0001]: undefined variable `cont`
```

**Step 3.** Every code can be explained, with an example and a fix:

```text
$ dksh --explain E0001
E0001: A name that was never declared
...
```

**Step 4.** A logic error runs happily. This script should list 1 2 3, but a range does not
include its end:

```text
cat > range.dksh <<< 'for (i in 1..3) {
  print("${i}\n")
}'
```

```console
$ dksh range.dksh
1
2
```

To see inside, print to *standard error* with `printErr`, so your debugging lines do
not mix with real output and can be removed later:

```text
cat > range.dksh <<< 'var total = 0
for (i in 1..3) {
  printErr("i=${i} total=${total}\n")
  total += i
}
print("${total}\n")'
```

```console
$ dksh range.dksh 2> /dev/null
3
```

Run it without `2> /dev/null` and you would see two `i=... total=...` lines. Seeing that `i`
never reaches 3 points at the range. The fix is `1..4` or `1..n + 1`.

**Step 5.** `dksh -x` prints each *command* the script runs, with the file and line
number, to standard error before running it. It shows the real arguments after DKSH has filled in
variables. It does not trace `print` or arithmetic; use `printErr` for those:

```text
cat > trace.dksh <<< 'var name = "a b"
echo hello $name'
```

```console
$ dksh -x trace.dksh 2>&1
+ trace.dksh:2: echo hello 'a b'
hello a b
```

**Step 6.** To keep a bug from coming back, keep the input that showed it. Run your fixed
script with the case that failed, and also with an easy one.

## Your task

The lab has `report.dksh`. It is meant to be run as `dksh report.dksh N` and print the
sum of the numbers 1 to N and the first N squares, for example for 3:

```text
sum: 6
squares: 1 4 9
```

It is broken on purpose, with three kinds of problem. Fix them so that it works for
any N of 1 or more. Do not rewrite it from scratch; follow the method:

1. Run `dksh -n report.dksh`. Fix what it reports. Repeat until it prints nothing.
2. Run `dksh report.dksh 3`. Compare with what it should print above.
3. Look inside with `printErr` if you cannot see why it is wrong. Remove your debugging
   lines at the end.

Edit with `nano report.dksh`, or change a line with `sed -i`. The three problems are
a missing character, a mistyped name, and numbers that stop one short.

## If something goes wrong

- **You made it worse.** Reset the lab, or copy the original text from the lesson
  hints. Completed lessons are kept.
- **`dksh -n` keeps reporting the same line.** The problem may be on the line above.
  Check each `(` has a `)` and each `{` has a `}`.
- **The sum is right but the squares are not.** There are two loops, each with its own
  range.
- **`sed -i` changed too much.** `sed -i 's/old/new/' file` changes the first match on every
  line. Use a longer `old` text, or an editor.
- **Debug lines show up in the checked output.** They went to standard output. Use
  `printErr`, not `print`.

## How to know it worked

`dksh -n report.dksh` prints nothing, and `dksh report.dksh 3` prints `sum: 6` and
`squares: 1 4 9`.

## Going further

DKSH also has an interactive debugger, `dksh --debug script.dksh`, which needs a real
terminal; `dksh --help` lists it. Bash has `bash -n` for syntax, `bash -x` for a trace
of every command (including arithmetic), and `set -u` to turn a mistyped variable into
an error instead of an empty string. The Bash lessons cover them.
