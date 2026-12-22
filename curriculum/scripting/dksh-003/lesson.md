# Exit status: telling the shell how it went

## What you will learn

- What an exit status is, and that 0 means success and anything else means "not".
- How to read the status of a command with `status(...)`, and how to set your
  own with `exit(n)`.
- How a script behaves when a command inside it fails.
- How to branch on a command's result with `if`, `||` and `status()`.
- The usual meaning of 0, 1 and 2, so that your scripts work well with other tools.
- How to keep a script going after a command that fails on purpose: `|| true`, `capture()`
  and `try`.

## Before you start

Finish "Script arguments and options". You need `if`, `args`, `print`, and a feel for
`cli.parse` or at least `len(args)`. A `grep` refresher helps: `grep -q WORD FILE`
searches a file for a word and prints nothing (`-q` means quiet).

## Words you will meet

- **`capture(...)`**: runs a command and hands back its output and status as a map, without
  stopping the script when it fails.
- **`try` / `catch`**: runs a block and lets you handle a failing command instead of stopping.
- **Exit status** (also called exit code or return code): a whole number from 0 to
  255 that a program leaves behind when it ends.
- **Success**: status 0. Every other number means the program did not do what was
  asked, and the number can say why.
- **Standard error**: the second output stream, meant for messages about problems.
  `printErr("text\n")` writes to it. It is separate from standard output, so a
  script's real result stays clean.
- **Usage error**: the script was used wrongly, for example with the wrong number of
  arguments. By convention its status is 2.

## Background

Programs cannot read each other's screens, so they use two channels. The *output*
carries the result. The *exit status* carries the verdict: did it work?

```text
grep -q apple notes.txt
        |
        +--> output: nothing (because of -q)
        +--> status: 0 found, 1 not found, 2 error such as a missing file
```

Screen-reader description: running `grep -q` prints nothing; instead it ends with a
number. Zero means it found the word, one means it did not, and two means something
went wrong, such as the file not existing.

Scripts, `if`, `&&`, `||` and other programs all read that number. That is why the
status matters: your own scripts are only useful to other tools if they also report
honestly.

| Status | Usual meaning |
|---|---|
| 0 | success |
| 1 | a plain "no" or a general failure |
| 2 | wrong use: bad option or wrong number of arguments |
| 3 to 125 | free for the script to define; say what they mean in its help |
| 126, 127 | the shell could not run a command (not executable, not found) |
| 128 and up | the program was stopped by a signal |

## Walkthrough

The lab contains `notes.txt`, a file of three lines. Use `cat notes.txt` to see it.

**Step 1.** Read a status. `status(COMMAND)` runs the command and gives you its
status. It never stops your script, even for a failing command. `print` writes text
with no extra line break, so end with `\n`:

```console
$ print("${status(grep -q apple notes.txt)}\n")
0
$ print("${status(grep -q kiwi notes.txt)}\n")
1
```

**Step 2.** A missing file is a different failure from "not found", and `grep` uses a
different number for it:

```console
$ print("${status(grep -q apple missing.txt 2> /dev/null)}\n")
2
```

`2> /dev/null` throws the complaint (the standard error) away so that only the
number shows.

**Step 3.** A script sets its own status with `exit(n)`. This one prints a line, then
ends with status 4:

```console
$ echo 'print("working\n"); exit(4)' > four.dksh
$ print("${status(dksh four.dksh)}\n")
working
4
```

**Step 4.** A script that does not call `exit` ends with status 0, unless a command
in it failed. DKSH stops a script at the first failing command and uses that
command's status. This script never reaches its last line:

```console
$ echo 'print("before\n"); grep -q kiwi notes.txt; print("after\n")' > stop.dksh
$ print("${status(dksh stop.dksh 2> /dev/null)}\n")
before
1
```

(That stopping is how DKSH works. Bash does not stop by default; its lessons come
separately.)

**Step 5.** Branch on a command. In `if`, write the command itself without
parentheses:

```console
$ if grep -q apple notes.txt { print("has apple\n") } else { print("no apple\n") }
has apple
```

**Step 6.** `||` means "or else do this". It runs the right side only when the left
side fails, and it also stops the script from ending at the failure:

```console
$ grep -q kiwi notes.txt || print("no kiwi\n")
no kiwi
```

**Step 7.** Use `status()` when you need to tell the failures apart. With more than
two outcomes, store the number and compare it:

```text
var st = status(grep -q -F -- $word $target 2> /dev/null)
if (st == 0) { ... } else if (st == 1) { ... } else { ... }
```

Two details in that line matter. `$word` becomes one argument even if it contains
spaces, so no quoting tricks are needed and the text cannot be run as a command.
`--` tells `grep` that nothing after it is an option, so a word that begins with `-`
is still treated as a word. `-F` means "fixed string": `.` is just a dot.

The last line of `notes.txt` is `-v is a flag`. With `--` the search finds it. Without
`--`, `grep` would take `-v` as an option and look for something else:

```console
$ print("${status(grep -q -F -- -v notes.txt)}\n")
0
```

**Step 8.** A command can fail even when it did its job. `grep -c` prints how many lines
matched, and when that number is 0 it **also** exits with status 1. In DKSH that ends the
script:

```console
$ echo 'print("count\n"); grep -c kiwi notes.txt; print("after\n")' > count.dksh
$ print("${status(dksh count.dksh 2> /dev/null)}\n")
count
0
1
```

(The `0` is `grep`'s own count.) You have three ways to keep going. Pick by what you need:

- **`|| true`** when you want the output and do not care about the status. In a `$( )`
  capture it gives the count `0` and the script goes on:

  ```text
  var n = $(grep -c kiwi notes.txt || true)
  ```

- **`capture(...)`** when you want the output **and** the status. It never stops the script. It
  returns a map with `out`, `err` and `status`:

  ```text
  var r = capture(grep -c kiwi notes.txt)
  print("count ${r.out} status ${r.status}\n")
  ```

- **`try { ... } catch (e) { ... }`** when you want to **react** to the failure. The error
  `e` has `e.status` and `e.argv` (the command as a list). It is the wrong tool for reading
  output: the command's text goes straight to the screen and `catch` does not receive it.

  ```text
  try { grep -c kiwi notes.txt } catch (e) { print("failed with ${e.status}\n") }
  ```

Another way, which also works in Bash, is a tool that exits 0 on a zero count, such as
`awk '/kiwi/ { n++ } END { print n + 0 }' notes.txt`. Bash does **not** stop at a failing
command unless you ask with `set -e`, so the same `grep -c` line behaves differently there.

## Your task

Write `hasword.dksh` in the lab's top folder. It is run as
`dksh hasword.dksh WORD FILE`:

1. If there are not exactly two arguments, write `usage: hasword WORD FILE` on
   standard error with `printErr`, print nothing on standard output, and exit with
   status 2.
2. If `FILE` contains `WORD`, print `found` and exit with status 0.
3. If `FILE` can be read but does not contain `WORD`, print `not found` and exit
   with status 1.
4. If `FILE` cannot be read, print `cannot search FILE` (with the real file name)
   and exit with status 3.

The search must be exact: `cherry` does not match `Cherry`; `.` is a plain dot and `-v`
is a plain word (the file has a line that contains it); `banana split` is one word to find.
Use `grep -q -F -- $word $target` inside `status()`. Add `2> /dev/null` so `grep` does not print its own complaint.

Try it with `dksh hasword.dksh apple notes.txt` and look at the status with
`print("${status(dksh hasword.dksh kiwi notes.txt)}\n")` before you validate.

## If something goes wrong

- **Every search says "not found" or "cannot search".** Check that you used `$word` and
  `$target`, not the text `word`. Also check you searched `args[1]`, the second
  argument, not `args[0]`.
- **Your script stops with an error message from `grep`.** A bare command that fails
  ends the script. Put it inside `status()`, which runs it and returns the number.
- **Exit status is always 0.** Without `exit(1)` the script ends normally. Call
  `exit` in the branches that must signal failure.
- **"fn has no members" or similar.** Functions take their value first and are called
  as `text.upper(s)`, `status(command)`, `exit(2)`.
- **A warning about hiding a built-in.** A variable named `file` hides DKSH's own `file`
  group. Pick another name such as `target`.
- **The usage message appears on the screen but the check fails.** It was printed
  with `print`, which is standard output. Use `printErr`.

## How to know it worked

`dksh hasword.dksh apple notes.txt` prints `found`. The status of
`dksh hasword.dksh kiwi notes.txt` is 1, of one with a missing file is 3, and of one
with no arguments is 2.

## Going further

A status above 125 usually means a signal ended the program, for example 130 for
Ctrl-C. In Bash the last status is `$?`; in DKSH it is `status()`. The Bash lessons
explain `$?` and `set -e`. `dksh --explain` and DKSH's own help describe the same
rules in more detail.
