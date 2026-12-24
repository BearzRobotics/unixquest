# When a command fails on purpose

## What you will learn

- Why some commands "fail" when nothing is wrong, such as `grep` finding no match.
- Three ways to keep a DKSH script going: `|| true`, `capture()` and `try`/`catch`.
- How to choose between them.
- How to tell "found nothing" (status 1) from "could not look" (status 2).

## Before you start

Finish "Exit status: telling the shell how it went" and "Columns with awk". You know that DKSH
stops a script at the first failing command and that `status()` reads a status.

## Words you will meet

- **`capture(...)`**: runs a command and returns a map with `out`, `err` and `status`. It
  never stops the script, whatever the status.
- **`try` / `catch`**: runs a block; if a command in it fails, the `catch` block runs with
  the error `e`, which has `e.status` and `e.argv` (the command as a list).
- **`|| true`**: "or else do the harmless `true`". The failure is handled, so the script goes on.
- **Map**: a collection of named values, written `{"name": value}`. You read one with
  `r.name` or `r["name"]`.
- **Exit-status convention of `grep`**: 0 = a line matched, 1 = no line matched, 2 = an
  error (such as a missing file).

## Background

A status is a message from the program, not a verdict. `grep` says 1 for "I looked, there is
nothing" and 2 for "I could not look". `grep -c` prints how many lines matched and **also**
exits 1 when that number is 0. The count is a good answer, yet the shell sees a failure:

```text
 grep -c kiwi words.txt
      |
      +--> prints "0"          <- the answer you wanted
      +--> exits with status 1 <- "no match", which DKSH treats as a failure
```

Because DKSH stops at a failing command, you must decide what each failure means:

```text
                    does the script need ...
   the output only        the output AND the status      to react to the failure
   |                      |                              |
   $( cmd || true )       capture( cmd )                 try { cmd } catch (e) { ... }
```

## Walkthrough

**Step 1.** Look at `words.txt` with `cat words.txt`. Three lines contain `apple`, none contain
`kiwi`.

**Step 2.** See the failure. This script prints a count and ends at the `grep`:

```text
cat > stops.dksh <<< 'print("start\n")
grep -c kiwi words.txt
print("end\n")'
```

```console
$ print("${status(dksh stops.dksh 2> /dev/null)}\n")
start
0
1
```

You see `start`, `grep`'s `0`, and the status 1. `end` never prints.

**Step 3.** `|| true` when you only want the text. `$( ... )` hands back the output:

```console
$ var n = $(grep -c kiwi words.txt || true)
$ print("n is ${n}\n")
n is 0
```

`|| true` throws the status away. That is a problem if you also need to tell "no match" from
"missing file", because both would look fine.

**Step 4.** `capture(...)` keeps both. It returns a map:

```console
$ var r = capture(grep -c kiwi words.txt)
$ print("out ${r.out}, status ${r.status}\n")
out 0, status 1
$ var m = capture(grep -c kiwi missing.txt)
$ print("status ${m.status}\n")
status 2
```

`r.out` is the output (here `0`), `r.status` the status. A missing file gives status 2 and
the complaint in `m.err`. Decide with `if`: status 0 or 1 means grep answered, 2 means it could not.

**Step 5.** `try`/`catch` when you want to react. It is for the failure itself, not for
reading output (the command's text goes straight to the screen):

```text
try {
    grep -q kiwi words.txt
} catch (e) {
    print("grep failed with status ${e.status}\n")
}
```

Use it for "if this step fails, print a message and clean up", not for counting.

**Step 6.** Put it together. This reads the count and refuses to report on a file it could
not read:

```text
var r = capture(grep -c -F -- $word $target)
if (r.status > 1) {
  print("cannot read ${target}\n")
  exit(3)
}
print(r.out + "\n")
```

(`capture` removes the final newline from `r.out`, so the script adds its own.)

## Your task

Write `tally.dksh`, run as `dksh tally.dksh WORD FILE`:

1. Print the number of lines in FILE that contain WORD (fixed text, so `.` is a dot, and `--`
   protects words that start with a dash) and exit with status 0, even when the number is 0.
2. If FILE cannot be read, print `cannot read FILE` and exit with status 3.
3. Without exactly two arguments, print nothing on standard output and exit with status 2.
   (`printErr(...)` writes to the error output.)

## If something goes wrong

- **The script stops and prints `error: command failed with status 1`.** A bare `grep -c`
  with a zero count. Use `capture()`.
- **The output is `3` with no newline after it.** `capture` removes the final newline from
  `r.out`. Print `r.out + "\n"`.
- **A missing file prints `0`.** You treated status 2 like a normal answer. Check
  `r.status > 1`.
- **`try` prints the count on the screen but you cannot use it.** That is what `try` does;
  use `capture()` for output.

## How to know it worked

Choose Validate my work in the lab menu. The checks run your script on several words and files.

## Further reference

- `man 1 grep` (EXIT STATUS); the DKSH language reference, "capture" and "try".
