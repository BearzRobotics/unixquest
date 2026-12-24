# Finding and fixing bugs

## What you will learn

- The three kinds of problem a script can have, and how each one shows itself.
- How to read an error message: the file, the line and what Bash expected.
- How to check a script without running it (`bash -n`).
- How to watch every command a script runs (`bash -x`), and how to turn a mistyped
  variable into an error (`set -u` or `bash -u`).
- How to look inside a script while it runs, with `echo ... >&2`.

## Before you start

Finish "When things go wrong". You should be able to read a short script and edit a file
with `nano` (save with Ctrl-O, leave with Ctrl-X) or with `sed`.

## Words you will meet

- **Bug**: a mistake in a program.
- **Syntax error**: Bash cannot understand the line. It is found before the script runs.
- **Name error**: the script uses a variable that was never set. Bash does **not** complain
  by default: it treats the name as empty text.
- **Logic error**: the script runs fine and gives the wrong answer. No message points at
  it.
- **Trace**: a log of what a program is doing, line by line.
- **Debugging**: finding and fixing bugs.

## Background

```text
syntax error ---> bash -n shows it, without running anything
name error   ---> bash -u (or set -u) turns it into an error
bash -x shows an empty value
logic error  ---> only the output tells you
look inside with a trace or echo >&2
```

Screen-reader description: syntax errors are found by `bash -n` before the script runs.
A mistyped variable name is silent in Bash, so you ask for strictness with `-u`. A logic
error is only visible in the wrong output, so you look at the values while the script
runs.

A good method: reproduce the problem with the smallest input, read the message, change
*one* thing, run again. Guessing in many places at once makes the real cause harder to
find.

## Walkthrough

**Step 1.** A syntax error is reported with the file and line. Here a `done` is missing, so
Bash reads to the end of the file looking for it. `bash -n` checks and does not run; its
status is 2 for an error, and it prints nothing when the script is fine:

```text
cat > broken.sh <<'DONE'
for i in 1 2 3; do
  echo $i
echo end
DONE
```

```console
$ bash -n broken.sh 2> /dev/null
$ echo $?
2
```

Without `2> /dev/null` you would see the message. Its exact words belong to Bash and
differ between versions, so read it but do not rely on it word for word:

```text
$ bash -n broken.sh
broken.sh: line 3: syntax error: unexpected end of file from `for' command on line 1
```

Note that Bash points to the line where it *gave up*, often the end of the file, not to
where the mistake is. Look at the line it names for the `for` or `if` that was left open.

**Step 2.** A name error is silent. A typo gives an empty value:

```text
cat > typo.sh <<'DONE'
count=5
echo "count is $cont"
DONE
```

```console
$ bash typo.sh
count is 
```

With `-u` the same script fails and says which name:

```console
$ bash -u typo.sh 2> /dev/null
$ echo "status $?"
status 1
```

```text
$ bash -u typo.sh
typo.sh: line 2: cont: unbound variable
```

**Step 3.** A logic error runs happily. `{1..3}` is fine, but `seq 1 $((n - 1))` stops short:

```console
$ n=3
$ for i in $(seq 1 $((n - 1))); do
>   echo $i
> done
1
2
```

To look inside, print to *standard error* with `>&2`, so your debugging lines do not
mix with the real output and can be removed later:

```console
$ total=0
$ for i in 1 2; do
>   echo "i=$i total=$total" >&2
>   total=$((total + i))
> done 2> /dev/null
$ echo $total
3
```

Run it without `2> /dev/null` and you would see two `i=... total=...` lines.

**Step 4.** `bash -x` prints each command, with the variables filled in, before it runs it.
Lines start with `+`. It goes to standard error:

```text
cat > trace.sh <<'DONE'
name="a b"
echo hello $name
DONE
```

```console
$ bash -x trace.sh 2>&1
+ name='a b'
+ echo hello a b
hello a b
```

Now you can see exactly what each command received. This also shows empty variables:
`+ echo 'sum: '` tells you a variable was empty.

**Step 5.** To keep a bug from coming back, keep the input that showed it. Run your fixed script
with the case that failed, and also with an easy one.

## Your task

The lab has `report.sh`. It is meant to be run as `bash report.sh N` and print the sum of
the numbers 1 to N and the first N squares, for example for 3:

```text
sum: 6
squares: 1 4 9
```

It is broken on purpose, with three kinds of problem. Fix it so that it works for any N
of 1 or more. Do not rewrite it from scratch; follow the method:

1. Run `bash -n report.sh`. Fix what it reports. Repeat until it prints nothing.
2. Run `bash report.sh 3` and compare with what it should print above.
3. Run `bash -u report.sh 3` and `bash -x report.sh 3` to look inside. Fix what they show.
   Remove your debugging lines at the end.

Edit with `nano report.sh`, or change a line with `sed -i`. The three problems are a
missing word that closes a loop, a mistyped variable name, and numbers that stop one short.

## If something goes wrong

- **You made it worse.** Reset the lab; completed lessons are kept.
- **`bash -n` points at the end of the file.** The mistake is an unclosed `for`, `if` or
  quote above it. Check each opener has its closer.
- **The sum is right but the squares are not.** There are two loops, each with its own
  condition.
- **`sed -i` changed too much.** `sed -i 's/old/new/' file` changes the first match on every
  line. Use a longer `old` text, or an editor.
- **Debug lines show up in the checked output.** They went to standard output. Use `>&2`.

## How to know it worked

`bash -n report.sh` prints nothing, `bash -u report.sh 3` prints no complaint, and
`bash report.sh 3` prints `sum: 6` and `squares: 1 4 9`.

## Going further

Many people check scripts with an outside program called ShellCheck, which finds
mistakes such as unquoted variables; it is not part of this lab. DKSH reports a mistyped
name before the script even runs; see the DKSH lesson on debugging. `set -x` and `set +x`
inside a script turn the trace on and off for just the part you suspect.
