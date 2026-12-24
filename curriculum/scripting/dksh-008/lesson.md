# When things go wrong: try, catch, finally

## What you will learn

- What an **error** is in a script, and what happens to a script that does not
  handle one.
- How to handle errors with `try`, `catch` and `finally`.
- How to tell kinds of errors apart (`FileError`, `CommandError`, `Error`).
- How to raise your own error with `error("message")`.
- The difference between a *quiet failure* (a status) and a *raised error*.

## Before you start

Finish "Reading input and files". You need loops, `file.lines`, `int()` and `exit`.

## Words you will meet

- **Error** (also called an **exception**): a problem that interrupts the normal flow
  of a script, such as reading a missing file or turning `"abc"` into a number.
- **Raise** (or **throw**): to signal an error.
- **Handle** (or **catch**): to deal with an error so the script can go on.
- **Stack**: the chain of function calls that led to an error. DKSH prints it in
  its error message.
- **Cleanup**: work that must happen however the script ends, such as removing a
  temporary file or printing a closing line.

## Background

Real inputs are untidy: files vanish, numbers are mistyped. A script has three choices
when something goes wrong:

```text
1. Do nothing    -> the script stops with an error message and a failure status.
2. Check first   -> if (isFile(f)) { ... }   fine when you know what to check.
3. Try and catch -> try { ... } catch (e) { ... }   when you can only find out by trying.
```

Screen-reader description: either the script lets the error stop it, or it checks
in advance whether a thing is safe, or it tries the thing and handles the error if one
is raised.

`try` and `catch` read like this: run the `try` block; if an error is raised
anywhere inside it, jump to `catch` and run that instead, with the error in the
variable you name. The block `finally` runs afterwards in every case, even when
nothing went wrong and even when the `catch` itself fails.

```dksh
try {
  ...risky work...
} catch (e) {
  ...what to do when it fails, e.message tells why...
} finally {
  ...always runs...
}
```

The kinds of error you meet:

| Class | When |
|---|---|
| `Error` | `error("text")`, and mistakes such as `int("abc")` or dividing by zero |
| `CommandError` | a command exits with failure (`e.status`, `e.argv`) |
| `FileError` | reading or writing a file fails (`e.path`) |

`catch (e: FileError)` catches only that kind. A plain `catch (e)` catches all
kinds and must come last.

## Walkthrough

Examples that fail run inside a `try`, so the console block shows the handled result.
Your scripts print with `print`, and `e.message` says what happened.

**Step 1.** What an uncaught error does. The script stops, DKSH writes a message to
standard error, and the status is 1:

```text
cat > t.dksh <<< 'print("start\n")
var n = int("abc")
print("not reached\n")'
```

```console
$ print("${status(dksh t.dksh 2> /dev/null)}\n")
start
1
```

**Step 2.** The same, handled. `catch (e)` receives the error; the script goes on:

```text
cat > t.dksh <<< 'try {
  var n = int("abc")
} catch (e) {
  print("could not read a number\n")
}
print("carrying on\n")'
```

```console
$ dksh t.dksh
could not read a number
carrying on
```

**Step 3.** `e.message` explains the error in DKSH's words. The exact wording belongs to
DKSH and may change between versions, so use it for people to read and do not compare
against it:

```text
try {
  file.read("missing.txt")
} catch (e) {
  print("${e.message}\n")
}
```

**Step 4.** Catch only the kind you expect. `catch (e: FileError)` ignores other kinds,
which carry on upward, so a real bug is not hidden:

```text
cat > t.dksh <<< 'try {
  file.read("missing.txt")
} catch (e: FileError) {
  print("cannot read ${e.path}\n")
}'
```

```console
$ dksh t.dksh
cannot read missing.txt
```

**Step 5.** `finally` runs whatever happens. Use it for closing lines and cleanup:

```text
cat > t.dksh <<< 'try {
  print("working\n")
} finally {
  print("cleaning up\n")
}'
```

```console
$ dksh t.dksh
working
cleaning up
```

**Step 6.** Raise your own error with `error("message")`. It is a plain `Error`, so a
`catch (e)` sees it:

```text
cat > t.dksh <<< 'fn half(n) {
  if (n % 2 != 0) {
    error("${n} is odd")
  }
  return n / 2
}
try {
  print("${half(8)}\n")
  print("${half(7)}\n")
} catch (e) {
  print("problem: ${e.message}\n")
}'
```

```console
$ dksh t.dksh
4
problem: 7 is odd
```

**Step 7.** A failing command raises a `CommandError` too, with its exit status. This
is how DKSH stops a script when a command fails, and the same mechanism lets you
catch it:

```text
cat > t.dksh <<< 'try {
  grep -q kiwi /dev/null
} catch (e: CommandError) {
  print("grep said ${e.status}\n")
}'
```

```console
$ dksh t.dksh
grep said 1
```

## Your task

Write `sumfile.dksh`. It is run as `dksh sumfile.dksh FILE`. `FILE` holds one number per
line. The script adds them up:

1. With anything but exactly one argument it writes `usage: sumfile FILE` on standard
   error, prints nothing on standard output, and exits with status 2.
2. Number the lines starting at 1. Remove spaces around each line. Ignore blank lines
   (but they still use up a line number).
3. If a line is not a whole number, print `line N: not a number` (N is its line number),
   count it as skipped, and carry on with the next line. Catch the error from
   `int(...)`, do not try to guess in advance.
4. When the whole file has been read, print `sum: S` and `skipped: K`.
5. If the file cannot be read (it does not exist, or it is a folder), print
   `FILE: cannot read` and make the script's status 1. Catch `FileError` for this.
6. In every case after step 1, the last thing printed is `end of report`. Use
   `finally` for it.

`exit(...)` ends a script at once, so choose the status in a variable, and call `exit`
after the whole `try` block is done.

## If something goes wrong

- **"end of report" is missing when the file is unreadable.** Put the print in `finally`,
  not at the end of the `try` block.
- **The script stops at the first bad line.** The inner `try` must wrap only the
  `int(...)` line, inside the loop. A `try` around the whole loop abandons it.
- **The status is 0 for a missing file.** After catching the error, set a variable and
  call `exit(thatVariable)` once everything else has finished.
- **The error is not caught.** `catch (e: FileError)` only takes file errors, and `int("abc")` raises
  an `Error`. Use a plain `catch (e)` for it.
- **Line numbers are off.** Count every line, including blank ones, before you skip.
- **`0x1f` or `1_000` count as numbers.** `int()` accepts those forms, which are
  numbers in DKSH, so they are not errors. The task data does not use them.
- **A warning about a hidden built-in.** Names like `path`, `status` and `file` are DKSH's own;
  pick other names for your variables, such as `target` and `code`.

## How to know it worked

`dksh sumfile.dksh numbers.txt` prints the three bad lines (3, 6 and 8), then
`sum: 29`, `skipped: 3` and `end of report`. `dksh sumfile.dksh nope.txt` prints
`nope.txt: cannot read` and `end of report` and ends with status 1.

## Going further

You can define error classes of your own that extend `Error`, and catch them by
class; DKSH's own help shows how. In Bash there is no `try`: scripts test a command's
status (`if ! cmd; then ... fi`), and run cleanup with `trap ... EXIT`. The Bash
lessons cover those.
