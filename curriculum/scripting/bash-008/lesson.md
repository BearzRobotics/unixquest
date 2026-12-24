# When things go wrong: set -e, traps and checks

## What you will learn

- What happens by default when a command in a Bash script fails (nothing: it keeps going).
- The three safety switches: `set -e`, `set -u` and `set -o pipefail`, and what each one
  does and does not catch.
- How to **check before you act** (`-r`, `-f`, a regular-expression test) and how to
  handle a failure on purpose with `||` and `if !`.
- How `trap ... EXIT` runs cleanup however the script ends.

## Before you start

Finish "Reading input and files". You need `while read`, `[ ]` and `[[ ]]` tests, `exit`
and `$?`.

## Words you will meet

- **Error**: a problem that interrupts the normal flow of a script, such as reading a
  missing file.
- **Fail fast**: stop at the first problem instead of carrying on with bad data.
- **Trap**: a command Bash runs when something happens, such as the script ending.
- **Cleanup**: work that must happen however the script ends, such as removing a temporary
  file or printing a closing line.
- **Pipeline**: commands joined with `|`, as in `sort file | uniq`.
- **Unset variable**: a variable that was never given a value.

## Background

Real inputs are untidy: files vanish and numbers are mistyped. Bash's default is the
risky one: after a failing command it carries on, with whatever is left. The switches
change that:

```text
set -e          stop the script when a command fails
set -u          treat an unset variable as an error instead of as empty text
set -o pipefail a pipeline fails if ANY part failed, not only the last one
```

Many scripts start with `set -euo pipefail`. These are helpful, but not magic:

- `set -e` ignores a failure in an `if` test, on the left of `&&` or `||`, after `!`,
  and in a few other places. A failure there is "checked", so it is not an error.
- `((count++))` fails when `count` was 0, because the expression's value is 0. Under
  `set -e` that stops the script, so use `count=$((count + 1))` instead.
- `set -u` does not catch a mistyped variable that is *assigned*; it catches reading one
  that was never set.

The most dependable method is still to check what you can know in advance, and to say
clearly what to do when a check fails:

```text
1. Do nothing    -> the script keeps going with bad data (the Bash default).
2. Check first   -> if [ -r "$f" ]; then ...; else report; fi
3. Fail fast     -> set -e, or  cmd || exit 1
4. Clean up      -> trap '...' EXIT
```

## Walkthrough

**Step 1.** `set -e` stops a script at the first failing command, with that command's
status:

```text
cat > e.sh <<'DONE'
set -e
echo a
false
echo b
DONE
```

```console
$ bash e.sh
a
$ echo "status $?"
status 1
```

**Step 2.** A *checked* failure does not stop it. After `||` you decide what happens next:

```text
cat > h.sh <<'DONE'
set -e
false || echo handled
echo continues
if ! false; then
  echo "not false"
fi
DONE
```

```console
$ bash h.sh
handled
continues
not false
```

**Step 3.** `set -u` turns reading a variable that was never set into an error and ends the
script with status 1:

```text
cat > u.sh <<'DONE'
set -u
echo "before"
echo "$nothing"
echo "after"
DONE
```

```console
$ bash u.sh 2> /dev/null
before
$ echo "status $?"
status 1
```

**Step 4.** A pipeline normally reports only the *last* command's status. `pipefail` reports
a failure from any part:

```console
$ bash -c 'false | cat; echo $?'
0
$ bash -c 'set -o pipefail; false | cat; echo $?'
1
```

**Step 5.** `trap 'COMMANDS' EXIT` runs when the script ends for any reason, even `exit`:

```text
cat > t.sh <<'DONE'
trap "echo cleanup" EXIT
echo work
exit 3
DONE
```

```console
$ bash t.sh
work
cleanup
$ echo "status $?"
status 3
```

The status of the script is still the one chosen by `exit`.

**Step 6.** Check before acting. `[ -r FILE ]` is true when the file can be read, and `-f` when
it is a regular file:

```console
$ if [ -f clean.txt ] && [ -r clean.txt ]; then
>   echo readable
> fi
readable
$ if [ -f . ] && [ -r . ]; then
>   echo readable
> else
>   echo "not a readable file"
> fi
not a readable file
```

**Step 7.** Test that text is a whole number before using it in arithmetic. `=~` matches a
regular expression: `^` start, `-?` an optional minus, `[0-9]+` one or more digits, `$`
the end:

```console
$ for x in 12 -5 abc 3x 1.5; do
>   if [[ $x =~ ^-?[0-9]+$ ]]; then
>     echo "$x is a number"
>   else
>     echo "$x is not"
>   fi
> done
12 is a number
-5 is a number
abc is not
3x is not
1.5 is not
```

(Arithmetic on text that is not a number gives surprising results in Bash: `$(( abc + 1 ))`
treats `abc` as an *unset variable* and gives 1. Check first.)

**Step 8.** A leading zero makes Bash read a number as octal: `$(( 08 + 1 ))` is an error. Use
`10#08` to force base 10 when numbers may have leading zeros:

```console
$ echo $(( 10#08 + 1 ))
9
```

## Your task

Write `sumfile.sh`. It is run as `bash sumfile.sh FILE`. `FILE` holds one number per line.
The script adds them up:

1. With anything but exactly one argument it writes `usage: sumfile FILE` on standard
   error, prints nothing on standard output, and exits with status 2.
2. From here on, the last thing printed, whatever happens, is `end of report`. Use
   `trap 'echo "end of report"' EXIT` right after step 1.
3. If `FILE` is not a regular file, or cannot be read (it does not exist, or it is a
   folder), print `FILE: cannot read` and exit with status 1.
4. Number the lines starting at 1. Remove spaces around each line. Ignore blank lines
   (but they still use up a line number).
5. If a line is not a whole number (optional minus, then digits), print
   `line N: not a number` (N is its line number) and count it as skipped; carry on with
   the next line. Check with `[[ $row =~ ^-?[0-9]+$ ]]`, do not run arithmetic on it first.
6. When the whole file has been read, print `sum: S` and `skipped: K`.

A good script may begin with `set -u`. Take care with `set -e` and `[ -z "$row" ] && continue`
(a failing test on the left of `&&` is "checked", so it is safe), and with `((n++))`
(it is not).

## If something goes wrong

- **"end of report" is missing when the file is unreadable.** Put the `trap` before the
  check that exits.
- **"end of report" appears after the usage message.** Set the trap *after* the argument
  check.
- **The script stops at the first bad line.** The number check belongs *inside* the loop and
  must not exit; print and `continue`.
- **The status is 0 for a missing file.** Call `exit 1` after printing.
- **"unbound variable".** `set -u` found a variable that was never given a value. Give it one
  before the loop (`sum=0`).
- **Line numbers are off.** Count every line, including blank ones, before you skip.
- **The last line is missing.** Use `while IFS= read -r line || [ -n "$line" ]`.

## How to know it worked

`bash sumfile.sh numbers.txt` prints the three bad lines (3, 6 and 8), then `sum: 29`,
`skipped: 3` and `end of report`. `bash sumfile.sh nope.txt` prints `nope.txt: cannot read`
and `end of report` and ends with status 1.

## Going further

`trap` can also catch signals: `trap 'rm -f "$tmp"; exit 130' INT` cleans up when someone
presses Ctrl-C. `set -E` and `trap ... ERR` run a command when any command fails (with
caveats). DKSH has `try`, `catch` and `finally` built into the language; see the DKSH
lesson on errors.
