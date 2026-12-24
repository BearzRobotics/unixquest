# Exit status: telling the shell how it went

## What you will learn

- What an exit status is, and that 0 means success and anything else means "not".
- How to read the status of the last command with `$?`, and how to set your own with
  `exit N`.
- That a Bash script *keeps going* after a failing command, unless told to stop with
  `set -e`.
- How to branch on a command's result with `if`, `&&` and `||`.
- The usual meaning of 0, 1 and 2, so that your scripts work well with other tools.

## Before you start

Finish "Script arguments and options". You need `$1`, `$#`, `if`, quoting and
`echo ... >&2`. A `grep` refresher helps: `grep -q WORD FILE` searches a file for a word
and prints nothing (`-q` means quiet).

## Words you will meet

- **Exit status** (also exit code or return code): a whole number from 0 to 255 that a
  program leaves behind when it ends.
- **Success**: status 0. Every other number means "not", and the number can say why.
- **Standard error**: the second output stream, meant for messages about problems.
  `echo "text" >&2` writes to it. It is separate from standard output, so a script's
  real result stays clean.
- **Usage error**: the script was used wrongly, for example with the wrong number of
  arguments. By convention its status is 2.
- **`$?`**: Bash's name for the status of the most recent command.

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
number. Zero means it found the word, one means it did not, and two means something went
wrong, such as the file not existing.

`if`, `&&`, `||` and other programs all read that number. That is why it matters that
your own scripts report honestly.

| Status | Usual meaning |
|---|---|
| 0 | success |
| 1 | a plain "no" or a general failure |
| 2 | wrong use: bad option or wrong number of arguments |
| 3 to 125 | free for the script to define; say what they mean in its help |
| 126, 127 | the shell could not run a command (not executable, not found) |
| 128 and up | the program was stopped by a signal |

## Walkthrough

The lab contains `notes.txt`, a file of four lines. Use `cat notes.txt` to see it.

**Step 1.** `$?` holds the status of the last command. Print it with `echo`:

```console
$ grep -q apple notes.txt
$ echo $?
0
$ grep -q kiwi notes.txt
$ echo $?
1
```

**Step 2.** A missing file is a different failure from "not found", and `grep` uses a
different number for it:

```console
$ grep -q apple missing.txt 2> /dev/null
$ echo $?
2
```

`2> /dev/null` throws the complaint (standard error) away so that only the number shows.

**Step 3.** A script sets its own status with `exit N`. This one prints a line and ends
with status 4:

```text
cat > four.sh <<'DONE'
echo working
exit 4
DONE
```

```console
$ bash four.sh
working
$ echo $?
4
```

**Step 4.** A script that does not call `exit` ends with the status of its *last*
command. Bash does **not** stop at a failing command by default:

```text
cat > go.sh <<'DONE'
echo before
grep -q kiwi notes.txt
echo after
DONE
```

```console
$ bash go.sh
before
after
$ echo $?
0
```

Both lines printed, and the status is 0 because the last command, `echo after`, worked.
The failure in the middle was ignored. `set -e` at the top of a script changes that:
the script stops at the first command that fails, with that command's status:

```text
cat > stop.sh <<'DONE'
set -e
echo before
grep -q kiwi notes.txt
echo after
DONE
```

```console
$ bash stop.sh
before
$ echo $?
1
```

(`set -e` has exceptions, such as a command used as an `if` condition or on the left of
`&&` and `||`; those are covered in the lesson about errors.)

**Step 5.** Branch on a command. `if` takes the command itself:

```console
$ if grep -q apple notes.txt; then
>   echo "has apple"
> else
>   echo "no apple"
> fi
has apple
```

**Step 6.** `||` means "or else do this": the right side runs only if the left side fails.
`&&` means "and then": it runs only if the left side worked:

```console
$ grep -q kiwi notes.txt || echo "no kiwi"
no kiwi
$ grep -q apple notes.txt && echo "found apple"
found apple
```

**Step 7.** `$?` is replaced by every command, even `echo`. Save it at once if you need it
twice:

```console
$ grep -q kiwi notes.txt
$ st=$?
$ echo "saved $st"
saved 1
$ echo "now $?"
now 0
```

**Step 8.** Quote the variables, and stop options with `--`, so that a word such as
`-v` is searched for rather than obeyed. `-F` means "fixed string": a `.` is just a dot.
The last line of `notes.txt` is `-v is a flag`:

```console
$ word=-v
$ grep -q -F -- "$word" notes.txt
$ echo $?
0
```

## Your task

Write `hasword.sh` in the lab's top folder. It is run as
`bash hasword.sh WORD FILE`:

1. If there are not exactly two arguments, write `usage: hasword WORD FILE` on standard
   error, print nothing on standard output, and exit with status 2.
2. If `FILE` contains `WORD`, print `found` and exit with status 0.
3. If `FILE` can be read but does not contain `WORD`, print `not found` and exit with
   status 1.
4. If `FILE` cannot be read, print `cannot search FILE` (with the real file name) and
   exit with status 3.

The search must be exact: `cherry` does not match `Cherry`; `pie apple` is one two-word text that is not in the file (the words are there, but in the other order); `.` is a plain dot and `-v`
is a plain word (the file has a line that contains it); `banana split` is one word to
find. Use `grep -q -F -- "$word" "$target"`, add `2> /dev/null` so `grep` does not print
its own complaint, and read its status with `$?` straight away. `grep` ends with 0 (found),
1 (not found) or 2 (an error such as an unreadable file).

Try it with `bash hasword.sh apple notes.txt`, and look at the status with
`bash hasword.sh kiwi notes.txt; echo $?` before you validate.

## If something goes wrong

- **Every search says "not found" or "cannot search".** Check that you used `"$word"` and
  `"$target"`, with the dollar signs, and that `$2` is the file.
- **The status is always 0.** Without `exit 1` the script ends normally, and the last
  `echo` succeeded. Call `exit` in the branches that must signal failure.
- **The status is wrong after an `echo`.** `$?` already belongs to the `echo`. Save
  `st=$?` immediately after `grep`.
- **The usage message appears but the check fails.** It was printed on standard output. Add
  `>&2`.
- **"integer expression expected".** Compare numbers with `-eq`: `[ "$st" -eq 0 ]`.
  `=` compares text.
- **Unquoted `$word` breaks on `banana split`.** Always write `"$word"`.

## How to know it worked

`bash hasword.sh apple notes.txt` prints `found`. The status of
`bash hasword.sh kiwi notes.txt` is 1, of one with a missing file is 3, and of one with
no arguments is 2.

## Going further

A status above 125 usually means a signal ended the program, for example 130 for
Ctrl-C. In DKSH, the same idea is written `status()`; see the DKSH lessons. Bash has
two more switches that scripts often add next to `set -e`: `set -u` makes a mistyped
variable an error, and `set -o pipefail` makes a pipeline fail if any part failed.
Both are covered in the lesson on errors.
