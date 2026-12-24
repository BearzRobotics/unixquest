# Making decisions in a script

## What you will learn

- How to choose between several actions with `if`, `else if` and `else`.
- The comparison operators (`==`, `!=`, `<`, `>`, `<=`, `>=`) and the combining
  words `&&` (and), `||` (or) and `!` (not).
- How to ask about a file: does it exist, is it a file or a folder, how big is it.
- How to keep a script readable when it has many cases.

## Before you start

Finish "Exit status". You need `if`, `print`, `exit`, `args` and `printErr`.

## Words you will meet

- **Condition**: a question whose answer is true or false, such as `size == 0`.
- **Boolean**: a value that is either `true` or `false`.
- **Operator**: a symbol that works on values: `==` asks "are these equal?",
  `&&` means both must be true.
- **Branch**: one of the paths a script can take after a decision.
- **`null`**: DKSH's value for "nothing there". `path.type` gives `null` for a path
  that does not exist.

## Background

A script that always does the same thing is a recording. A script that looks at its
situation and picks a path is a tool. `if` is how it looks:

```text
        path.type(p)
             |
   +---------+---------+
 null       "dir"    "file"
   |          |          |
"missing"  count items   check size
```

Screen-reader description: the script asks what kind of thing the path is. If there is
nothing, it says "missing". If it is a folder, it counts the items. If it is a file, it
checks the size.

The operators:

| Operator | Meaning | Example |
|---|---|---|
| `==` `!=` | equal, not equal | `n == 0` |
| `<` `<=` `>` `>=` | smaller, at most, larger, at least | `n >= 10` |
| `&&` | and (both true) | `n > 0 && n < 10` |
| `\|\|` | or (at least one true) | `n == 0 \|\| n == 1` |
| `!` | not | `!hidden` |

Text compares with `==` too: `kind == "file"`. Letters count: `"File"` is not `"file"`.
Use parentheses to group, for example `(a || b) && c`.

## Walkthrough

The lab holds `notes.txt` (a small file), `empty.txt`, a folder `docs`, a hidden file
`.secret`, an empty hidden file `.nothing` and an empty folder `empty-dir`. Use `ls -a` to see them all.

**Step 1.** Ask what something is. `path.type` says `file`, `dir` (a folder) or
`link`, or `null` when nothing is there. Print a value with `print("${...}\n")`:

```console
$ print("${path.type("notes.txt")} ${path.type("docs")} ${path.type("nothing")}\n")
file dir null
```

**Step 2.** `path.stat(p)` gives facts about a file as a record. Read one field
with a dot. `size` is the number of bytes:

```console
$ print("${path.stat("notes.txt").size} ${path.stat("empty.txt").size}\n")
12 0
```

**Step 3.** A script with two outcomes. Everything between the braces `{ }` belongs to
that branch:

```text
cat > t.dksh <<< 'var p = args[0]
if (path.type(p) == null) {
  print("nothing\n")
} else {
  print("something\n")
}'
```

```console
$ dksh t.dksh notes.txt
something
$ dksh t.dksh ghost
nothing
```

**Step 4.** Three or more outcomes use `else if`. The first condition that is true
wins, and the rest are skipped, so put the most specific case first:

```text
cat > t.dksh <<< 'var n = int(args[0])
if (n < 0) {
  print("negative\n")
} else if (n == 0) {
  print("zero\n")
} else {
  print("positive\n")
}'
```

```console
$ dksh t.dksh -5
negative
$ dksh t.dksh 0
zero
$ dksh t.dksh 8
positive
```

`int(text)` turns text such as `"8"` into the number 8, so that it can be compared
as a number. Arguments always arrive as text.

**Step 5.** Combine conditions with `&&` and `||`. DKSH stops looking as soon as the
answer is known, so `a && b` never evaluates `b` when `a` is false:

```text
cat > t.dksh <<< 'var n = int(args[0])
if (n >= 10 && n <= 99) {
  print("two digits\n")
} else {
  print("not two digits\n")
}'
```

```console
$ dksh t.dksh 42
two digits
$ dksh t.dksh 7
not two digits
```

**Step 6.** Give a condition a name when it is long. It stays readable, and a
`bool` is just a value:

```text
cat > t.dksh <<< 'var name = args[0]
var hidden = text.startsWith(name, ".")
if (hidden) {
  print("hidden\n")
} else {
  print("visible\n")
}'
```

```console
$ dksh t.dksh .secret
hidden
$ dksh t.dksh notes.txt
visible
```

**Step 7.** `args` has a count. Refuse the wrong number early, as in the last lesson,
then the rest of the script can trust `args[0]`:

```text
if (len(args) != 1) {
  printErr("usage: describe PATH\n")
  exit(2)
}
```

## Your task

Write `describe.dksh` in the lab's top folder. It is run as
`dksh describe.dksh PATH` and prints one line about `PATH`. The text is exact:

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

Tools: `path.type(p)`, `path.stat(p).size`, `len(file.list(p))` (the number of items
in a folder), `path.base(p)` (the last part of a path) and
`text.startsWith(text, prefix)`. An empty hidden file counts as an empty file. The name is the last part of the path,
so `./notes.txt` is not hidden even though the text starts with a dot.
Work out the order of your tests before writing: which cases must be decided first?

## If something goes wrong

- **A folder reported as a file, or the reverse.** `path.type` returns `"dir"` for a
  folder, not `"folder"`.
- **`null` is printed as text.** Test for `null` first and print "missing" there.
- **"1 items".** The task asks for the word `items` always; a folder of one item is
  written `folder, 1 items` here. (Real programs would say "1 item", but exact output
  is what scripts compare.)
- **Hidden check fails for `docs/.x`.** Test the last part of the path with
  `path.base(p)`, not the whole path.
- **The status is 0 for a missing path.** Call `exit(1)` after printing.
- **"cannot compare ..." or a type error.** An argument is text. `int("8")` makes it a
  number; comparing text to a number is an error.

## How to know it worked

`dksh describe.dksh notes.txt` prints `notes.txt: file, 12 bytes`, `describe.dksh
docs` prints `docs: folder, 2 items`, and `dksh describe.dksh ghost` prints
`ghost: missing` and ends with status 1.

## Going further

`switch` is DKSH's way to compare one value with many (the Bash equivalent is `case`).
For a long list of tests on one value it can read better than a chain of `else if`:
see DKSH's own help for the exact form. Bash tests files with `[ -f FILE ]` and `[ -d
DIR ]`; the Bash lessons cover those.
