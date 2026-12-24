# Stopping on failure: set -e

## What you will learn

- What `set -e` does: stop a Bash script at the first command that fails.
- Why it is useful, and why `grep -c` with a count of 0 trips it.
- How to keep going after a failure you expected: `|| true` and `|| rc=$?`.
- What `set -u` and `set -o pipefail` add.
- How this differs from DKSH, which stops on failure by default.

## Before you start

Finish "Finding and fixing bugs" and "Columns with awk". You know exit statuses and `if`.

## Words you will meet

- **`set -e`** (also called **errexit**): tells Bash to exit when a command fails.
- **`set -u`** (**nounset**): treats using a variable that was never set as an error.
- **`set -o pipefail`**: a pipeline fails if **any** command in it fails, not only the last.
- **Exit status convention of `grep`**: 0 = a line matched, 1 = no line matched, 2 = an
  error such as a missing file.
- **`rc`**: a common name for a variable that holds a return code.
- **Strict mode**: a nickname for starting a script with `set -eu` (and often `-o pipefail`).

## Background

By default Bash is relaxed: when a command fails the script simply goes on to the next line.
That can hide trouble: if `cd build` fails, the next `rm -rf *` runs in the wrong folder.
`set -e` makes the script stop at the failure instead:

```text
 without set -e                       with set -e
 ----------------                     ----------------
 cd missing   -> fails, ignored       cd missing   -> fails, script ends (status 1)
 rm -f *      -> runs anyway!         (rm never runs)
```

DKSH is strict by default (see "Exit status" and "When a command fails on purpose"). In Bash you
choose it. Both stop when `grep -c` finds no match, because `grep -c` exits 1 for a zero count.

`set -e` has exceptions: a failure is **not** fatal in an `if` condition, on the left of
`&&` or `||`, or after `!`. That is how you say "I expected this might fail".

## Walkthrough

**Step 1.** `words.txt` has three lines with `apple` and none with `kiwi`. Without `set -e`
the failure is ignored:

```text
cat > a.sh <<'DONE'
echo start
grep -c kiwi words.txt
echo end
DONE
```

```console
$ bash a.sh
start
0
end
```

**Step 2.** Add `set -e` and the script stops at the `grep`. (`|| echo "status $?"` shows the
status without ending your own shell.)

```text
cat > b.sh <<'DONE'
set -e
echo start
grep -c kiwi words.txt
echo end
DONE
```

```console
$ bash b.sh || echo "status $?"
start
0
status 1
```

`grep` printed its answer, `0`, but exited with 1, so Bash stopped before `end`.

**Step 3.** `|| true` marks a failure as fine. Use it when you want the output and do not
care about the status:

```text
cat > c.sh <<'DONE'
set -e
n=$(grep -c kiwi words.txt || true)
echo "n=$n"
echo end
DONE
```

```console
$ bash c.sh
n=0
end
```

**Step 4.** When you must tell "no match" (1) from "could not read" (2), keep the status:
`|| rc=$?` runs only on failure and stores the status, so the script goes on:

```text
cat > d.sh <<'DONE'
set -e
rc=0
n=$(grep -c kiwi missing.txt 2>/dev/null) || rc=$?
echo "rc=$rc"
DONE
```

```console
$ bash d.sh
rc=2
```

Set `rc=0` first so it is defined when nothing fails. With a zero count the same line gives
`rc=1` and `n` is `0`.

**Step 5.** `set -u` makes a typo in a variable name an error instead of an empty string:

```text
cat > h.sh <<'DONE'
set -eu
echo "$undefined_name"
echo end
DONE
```

```console
$ bash h.sh
h.sh: line 2: undefined_name: unbound variable
```

**Step 6.** A pipeline normally takes the status of its **last** command, so `set -e` misses
a failure earlier in it. `set -o pipefail` fixes that:

```text
cat > e.sh <<'DONE'
set -e
cat missing.txt 2>/dev/null | wc -l
echo end
DONE
```

```console
$ bash e.sh
0
end
```

```text
cat > f.sh <<'DONE'
set -eo pipefail
cat missing.txt 2>/dev/null | wc -l
echo end
DONE
```

```console
$ bash f.sh || echo "status $?"
0
status 1
```

In `e.sh` the failed `cat` is hidden by the successful `wc`. In `f.sh` the script stops.

**Step 7.** A good script start for this lesson:

```text
#!/bin/bash
set -eu
```

## Your task

Write `tally.sh`, run as `bash tally.sh WORD FILE`, and start it with `set -eu`:

1. Print the number of lines in FILE that contain WORD (fixed text, so `.` is a dot, and `--`
   protects words that start with a dash). Exit 0 even when the number is 0.
2. If FILE cannot be read, print `cannot read FILE` and exit with status 3.
3. Without exactly two arguments, print nothing on standard output and exit 2
   (`echo ... >&2` writes to the error output).

## If something goes wrong

- **The script stops silently on a word that is not there.** `grep -c` exited 1 and
  `set -e` ended the script. Add `|| rc=$?` to the command.
- **`rc: unbound variable`.** With `set -u` you must set `rc=0` before using it.
- **A missing file prints `0`.** You did not check `rc`. Status 2 means it could not look.
- **`n=$(...) || rc=$?` seems to ignore a failure.** That is its job. Check `rc` after it.

## How to know it worked

Choose Validate my work in the lab menu. The checks run your script on several words and files.

## Further reference

- `man bash`, section "SHELL BUILTIN COMMANDS", the `set` command; `man 1 grep` (EXIT STATUS).
- Bash's `set -e` has surprising edge cases (functions, subshells, `local x=$(cmd)`); many
  people prefer explicit `|| exit` checks. DKSH makes the strict behaviour the default.
