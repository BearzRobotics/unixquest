# Script arguments and options

## What you will learn

- How a script gets the words typed after its name, as a group and one by one.
- What an **option** is (`-u`, `-p TEXT`), and how `getopts` reads options for you.
- How `shift` removes the options so the rest are plain words.
- Why a script should refuse options it does not know, and what exit status 2 means.

## Before you start

Finish "Your first Bash script". You need `$1`, `"$@"`, quoting and `chmod`.

## Words you will meet

- **Argument**: any word typed after the script's name.
- **Option** (also **flag** or **switch**): an argument starting with `-` that changes
  how the script behaves. Bash's `getopts` handles *short* options: one dash and one
  letter, such as `-u`. (Long options like `--upper` are not handled by it.)
- **Option with a value**: an option followed by the text it needs, `-p TEXT`.
- **Positional arguments**: the words left over after the options are taken out.
- **Exit status**: the number a program leaves behind. 0 is success; a script used the
  wrong way conventionally ends with 2.

## Background

Reading `$1`, `$2` by hand works for one or two arguments. Once options appear, you
would have to look for `-u` anywhere and remember what came after `-p`. Bash has a
built-in command for the job, `getopts`. You describe the options, and `getopts`
reads them one per call:

```text
./shout.sh -u -p "Log: " disk full
            |    |   |    +---- left over, positional: $1=disk $2=full
            |    +---+-------- option p with its value, in $OPTARG
            +----------------- option u
```

Screen-reader description: the script is run with two options and two words. `getopts`
hands out `u`, then `p` with its value `Log: `, and the words `disk` and `full` remain
as the positional arguments.

The pieces you use:

| Name | Meaning |
|---|---|
| `getopts ":up:" opt` | the option letters; a letter followed by `:` takes a value; the leading `:` means *you* will report problems |
| `$opt` | the letter just found; `?` for an unknown letter, `:` for a missing value |
| `$OPTARG` | the value of an option that takes one |
| `$OPTIND` | the position of the next argument to look at |
| `shift N` | drop the first N arguments, so `$1` becomes what was `$(N+1)` |
| `"$@"` | all positional arguments, each kept whole |
| `"$*"` | all of them joined into one string with spaces |

## Walkthrough

**Step 1.** The whole list. `"$@"` keeps each word; a loop over it is the safe way to visit
them:

```text
cat > t.sh <<'DONE'
#!/usr/bin/env bash
for w in "$@"; do
  echo "[$w]"
done
DONE
```

```console
$ bash t.sh red 'green apple'
[red]
[green apple]
```

**Step 2.** `"$*"` joins everything into one string:

```text
cat > t.sh <<'DONE'
#!/usr/bin/env bash
line="$*"
echo "$line"
DONE
```

```console
$ bash t.sh red green blue
red green blue
```

**Step 3.** Read one on/off option with `getopts`. A `while` loop calls it until it runs
out of options, and `case` picks what to do for each letter:

```text
cat > t.sh <<'DONE'
#!/usr/bin/env bash
loud=no
while getopts ":l" opt; do
  case "$opt" in
    l) loud=yes ;;
  esac
done
echo "loud=$loud"
DONE
```

```console
$ bash t.sh
loud=no
$ bash t.sh -l
loud=yes
```

**Step 4.** After the loop, `shift` drops the options, so the words are `$1`, `$2`, and `"$@"`
again. `$OPTIND` is how many arguments were used up, plus one:

```text
cat > t.sh <<'DONE'
#!/usr/bin/env bash
while getopts ":l" opt; do
  :
done
shift $((OPTIND - 1))
echo "words: $*"
DONE
```

```console
$ bash t.sh -l hello there
words: hello there
```

**Step 5.** An option with a value is a letter followed by a colon. The value arrives in
`$OPTARG`:

```text
cat > t.sh <<'DONE'
#!/usr/bin/env bash
while getopts ":n:" opt; do
  case "$opt" in
    n) echo "n is $OPTARG" ;;
  esac
done
DONE
```

```console
$ bash t.sh -n 4
n is 4
$ bash t.sh -n4
n is 4
```

**Step 6.** Report wrong use yourself. With the leading `:`, an unknown letter sets `opt` to
`?`, and a missing value sets it to `:`. Print the usage to standard error with `>&2`,
and exit with status 2:

```text
cat > t.sh <<'DONE'
#!/usr/bin/env bash
while getopts ":n:" opt; do
  case "$opt" in
    n) ;;
    *)
    echo "usage: t [-n N]" >&2
    exit 2
    ;;
  esac
done
DONE
```

```console
$ echo "$(bash t.sh -x 2>&1; echo "status $?")"
usage: t [-n N]
status 2
```

**Step 7.** A lone `--` means "no more options". `getopts` stops there, and what follows stays:

```text
cat > t.sh <<'DONE'
#!/usr/bin/env bash
while getopts ":u" opt; do
  :
done
shift $((OPTIND - 1))
echo "$*"
DONE
```

```console
$ bash t.sh -- -u
-u
```

## Your task

Write `shout.sh` in the lab's top folder. It must:

1. Print all its words on **one line**, separated by single spaces, ending with a line
   break. `bash shout.sh hello world` prints `hello world`.
2. Accept `-u`, which prints the words in capital letters: `HELLO WORLD`. In Bash 4
   and later, `${line^^}` gives the capital-letter version of `$line`.
3. Accept `-p TEXT` (also written `-pTEXT`), which prints the text *in front of* the words,
   exactly as given. `-u` must not change the prefix: `./shout.sh -u -p 'Log: ' disk full`
   prints `Log: DISK FULL`. Joined options such as `-up 'note:'` work with `getopts` for
   free.
4. Stop with exit status 2 and print nothing on standard output when given an option it
   does not know (`-x`, or `--upper`) or `-p` without a value. Write
   `usage: shout [-u] [-p PREFIX] WORD...` on standard error.

Use `printf '%s%s\n' "$prefix" "$line"` to print: unlike `echo` it never treats a
word such as `-n` as an option. Try several combinations before you validate. The
trainer checks the syntax, then runs the script with sets of arguments and compares
the output and exit status exactly.

## If something goes wrong

- **A word starting with `-` is taken as an option.** That is how options work. Put `--`
  before the words.
- **`-u` shows up in the output.** `shift $((OPTIND - 1))` is missing, so the options are
  still in `"$@"`.
- **Words run together.** Use `"$*"` to join with spaces, not `$@`.
- **"command not found" for `${line^^}`.** You are using an old Bash (before 4). Use
  `tr a-z A-Z` instead: `line=$(printf '%s' "$line" | tr a-z A-Z)`.
- **The prefix is shouted too.** Make the words uppercase first, then add the prefix.
- **The script ignores `-x`.** There is no `*)` branch in the `case`, so unknown letters
  are silently skipped.
- **`getopts` prints its own message.** You left out the `:` at the start of the option
  string.

## How to know it worked

`./shout.sh -u -p 'Log: ' disk full` prints `Log: DISK FULL`; `./shout.sh -x` prints only
a usage message (on standard error); `bash -n shout.sh` prints nothing.

## Going further

`getopts` only knows short options. Long options (`--upper`) need a hand-written `case`
loop over `"$1"` with `shift`, or the separate program `getopt`, whose behaviour
differs between systems. DKSH's own `cli.parse` handles both kinds and writes
`--help` for you; that is covered in the DKSH scripting lessons.
