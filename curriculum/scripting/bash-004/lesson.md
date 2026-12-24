# Making decisions in a script

## What you will learn

- How to choose between several actions with `if`, `elif` and `else`.
- The tests in square brackets: file tests (`-e`, `-f`, `-d`, `-s`), number tests (`-eq`,
  `-lt`) and text tests (`=`, `!=`, `-z`).
- The combining words `&&` (and), `||` (or) and `!` (not), and the difference between
  `[ ... ]` and `[[ ... ]]`.
- How `case` compares one value with several patterns.
- How to find out the size of a file, and the name part of a path.

## Before you start

Finish "Exit status". You need `if`, `$?`, `exit` and `echo ... >&2`.

## Words you will meet

- **Condition**: a question whose answer is yes or no, such as "does this file exist?".
- **Test**: a command whose job is to answer a condition with its exit status: 0 for
  yes, non-zero for no. `[ ... ]` is one (also written `test ...`).
- **Branch**: one of the paths a script can take after a decision.
- **Pattern**: text with wildcards such as `*` that stands for many possible texts.
- **Hidden file**: a file whose name starts with a dot.

## Background

`if` in Bash does not look at true or false values. It runs a command and looks at its
exit status. `[ ... ]` is just a command, and it needs the spaces:

```text
if [ -d "$p" ]; then      <-- runs the test command "[" with the arguments -d, $p, and "]"
  echo "folder"
fi
```

Screen-reader description: `if` runs a command. Here the command is the bracket test,
which asks whether `$p` is a folder. A status of 0 means yes, and the `then` part runs.

The common tests:

| Test | True when |
|---|---|
| `-e P` | something exists at path P |
| `-f P` / `-d P` | P is a regular file / a folder |
| `-s P` | P exists and is not empty |
| `-r P` `-w P` `-x P` | P can be read / written / run by you |
| `-z S` / `-n S` | the text S is empty / not empty |
| `A = B` / `A != B` | the texts are equal / different |
| `N -eq M`, `-ne`, `-lt`, `-le`, `-gt`, `-ge` | numbers: equal, different, less, at most, more, at least |

Combine with `&&`, `||` and `!`, for example `[ -f "$p" ] && [ ! -s "$p" ]`. The newer
`[[ ... ]]` (Bash, not every shell) is friendlier: it does not split words, so quotes
matter less; it allows `&&` and `||` inside; and its `==` understands patterns:
`[[ $name == .* ]]` is true for names starting with a dot.

## Walkthrough

The lab holds `notes.txt` (a small file), `empty.txt`, a folder `docs`, a hidden file
`.secret`, an empty hidden file `.nothing` and an empty folder `empty-dir`. Use `ls -a`
to see them all.

**Step 1.** A test prints nothing; read its status:

```console
$ [ -f notes.txt ]
$ echo $?
0
$ [ -d notes.txt ]
$ echo $?
1
$ [ -e ghost ]
$ echo $?
1
```

**Step 2.** The usual form is `if TEST; then ...; else ...; fi`:

```console
$ if [ -d docs ]; then
>   echo "docs is a folder"
> else
>   echo "no folder"
> fi
docs is a folder
```

**Step 3.** Three or more outcomes use `elif`. The first test that is true wins:

```console
$ n=5
$ if [ "$n" -lt 0 ]; then
>   echo negative
> elif [ "$n" -eq 0 ]; then
>   echo zero
> else
>   echo positive
> fi
positive
```

**Step 4.** Numbers use `-lt` and friends; text uses `=`. Mixing them up is the most common
mistake: `[ 10 = 10.0 ]` is false, because the texts differ, while `[ 10 -eq 10 ]` is true:

```console
$ [ 10 = 10.0 ]
$ echo $?
1
$ [ 7 -gt 3 ] && echo "7 is more than 3"
7 is more than 3
```

**Step 5.** Size of a file in bytes. `wc -c < FILE` prints just the number. `$( ... )` captures
what a command prints:

```console
$ size=$(wc -c < notes.txt)
$ echo "size is $size"
size is 12
```

**Step 6.** Name and folder parts of a path. `${p##*/}` removes everything up to the last `/`,
leaving the name:

```console
$ p=docs/a.txt
$ echo "${p##*/}"
a.txt
```

**Step 7.** `[[ ]]` can match a pattern. `*` means anything, so `.*` means "starts with a dot":

```console
$ name=.secret
$ if [[ $name == .* ]]; then
>   echo hidden
> else
>   echo visible
> fi
hidden
```

**Step 8.** `case` compares one value with patterns and runs the first match. Each branch ends
with `;;`. `*)` catches everything else:

```console
$ n=docs
$ case "$n" in
>   notes*)
>     echo "a note"
>     ;;
>   docs)
>     echo "the docs"
>     ;;
>   *)
>     echo "something else"
>     ;;
> esac
the docs
```

**Step 9.** `ls -A DIR` lists a folder including hidden names (but not `.` and `..`), and
`wc -l` counts lines, so together they count the items:

```console
$ ls -A docs | wc -l
2
```

## Your task

Write `describe.sh` in the lab's top folder. It is run as `bash describe.sh PATH` and
prints one line about `PATH`. The text is exact:

| What `PATH` is | It prints | Status |
|---|---|---|
| does not exist | `PATH: missing` | 1 |
| a folder with no items | `PATH: empty folder` | 0 |
| a folder with N items | `PATH: folder, N items` | 0 |
| a file with no bytes | `PATH: empty file` | 0 |
| a file with bytes whose name starts with `.` | `PATH: hidden file, N bytes` | 0 |
| any other file | `PATH: file, N bytes` | 0 |

Here `PATH` is the argument exactly as typed. If the script does not get exactly one
argument, it writes `usage: describe PATH` on standard error, prints nothing on
standard output, and exits with 2.

Hints on tools: `[ -e ... ]`, `[ -d ... ]`, `$(wc -c < "$p")`, `$(ls -A -- "$p" | wc -l)`,
`${p##*/}` and `[[ $name == .* ]]`. An empty hidden file counts as an empty file, so
decide the order of your tests before writing. The name is the last part of the path,
so `./notes.txt` is not hidden even though the text starts with a dot. Always quote
`"$p"` so that names with spaces work.

## If something goes wrong

- **"[: missing `]`" or "unary operator expected".** `[` needs a space after it and before
  `]`, and the variable should be quoted: `[ -d "$p" ]`.
- **A folder reported as a file, or the reverse.** Test `-d` before assuming a file.
- **"1 items".** The task asks for the word `items` always; a folder with one item is
  written `folder, 1 items` here. (Real programs would say "1 item", but scripts compare
  exact output.)
- **Hidden check fails for `docs/.x`.** Test the last part of the path, `${p##*/}`, not
  the whole path.
- **The status is 0 for a missing path.** Call `exit 1` after printing.
- **"integer expression expected".** The number came with spaces or was empty. Use
  `$(wc -c < "$p")`, which gives only digits in Linux's `wc`.

## How to know it worked

`bash describe.sh notes.txt` prints `notes.txt: file, 12 bytes`, `bash describe.sh docs` prints
`docs: folder, 2 items`, and `bash describe.sh ghost` prints `ghost: missing` and ends with
status 1.

## Going further

`[ ]` is available in every POSIX shell; `[[ ]]` only in Bash and a few others. A script
that must run under plain `sh` should stick to `[ ]` and `case`. DKSH's own comparisons
are ordinary expressions, `if (size == 0) { ... }`, with no brackets to remember; the
DKSH lessons cover them.
