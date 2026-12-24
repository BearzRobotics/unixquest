# Reading input and files

## What you will learn

- Where a script's input can come from: arguments, files and **standard input**.
- How to read a file line by line with `file.lines`, and all at once with `file.read`.
- How to read lines typed or piped in with `input()`.
- How to tidy text: `text.trim`, `text.split`, `text.startsWith`.
- How to write a result to a file with `file.write` and `file.append`.

## Before you start

Finish "Functions". You need loops, lists, `int()`, `isFile` and `exit`.

## Words you will meet

- **Standard input (stdin)**: the stream a program reads by default. It is the keyboard
  when you type, or whatever a pipe or `<` feeds in.
- **End of input**: the point where there is nothing more to read.
- **CSV** ("comma-separated values"): a text file in which each line holds values
  separated by commas, such as `mia,88`.
- **Trim**: remove spaces and line breaks from both ends of text.
- **Split**: cut text into a list at every separator.

## Background

Scripts get data from three places:

```text
dksh scores.dksh FILE        a file named by an argument
printf '...' | dksh scores.dksh      a pipe feeds standard input
dksh scores.dksh < scores.csv        a file feeds standard input
```

Screen-reader description: the script can be told the name of a file, or it can be given
text through a pipe or through `<`, and it reads that text as standard input.

A script that works on both is more useful: it can be the first or the middle
of a pipeline, like `grep` or `sort`. Real data is also untidy. It has blank lines,
comments and stray spaces. A careful script cleans each line before using it.

## Walkthrough

The lab has `scores.csv`. Use `cat scores.csv` to see its four lines (the first is a
comment).

**Step 1.** `file.lines(path)` gives the lines of a file, without the line break at the
end of each. A `for` loop visits them:

```text
cat > t.dksh <<< 'for (line in file.lines("scores.csv")) {
  print("[${line}]\n")
}'
```

```console
$ dksh t.dksh
[# class scores]
[mia,88]
[noah,92]
[zoe,92]
```

**Step 2.** The special name `"-"` means standard input, so the same loop reads from a
pipe:

```text
cat > t.dksh <<< 'for (line in file.lines("-")) {
  print("[${line}]\n")
}'
```

```console
$ printf 'one\ntwo\n' | dksh t.dksh
[one]
[two]
```

**Step 3.** `input()` reads one line, and gives `null` when there is no more. It is the tool
for scripts that ask something. The `orelse null` keeps a missing line from being
an error:

```text
cat > t.dksh <<< 'var first = input() orelse null
print("first: ${first}\n")'
```

```console
$ printf 'hello\nworld\n' | dksh t.dksh
first: hello
```

**Step 4.** `file.read(path)` returns the whole file as one string. `text.split(s, sep)`
cuts it:

```text
cat > t.dksh <<< 'var whole = file.read("scores.csv")
print("${len(text.split(whole, "\n"))}\n")'
```

```console
$ dksh t.dksh
5
```

(Five because the text ends with a line break, so the last piece is empty. Looping with
`file.lines` avoids that.)

**Step 5.** Clean and cut. `text.trim` removes spaces at the ends. `text.split(row, ",")` gives a
list of the pieces, and `int(...)` turns one into a number:

```text
cat > t.dksh <<< 'var parts = text.split("  mia , 88 ", ",")
print("${text.trim(parts[0])}=${int(text.trim(parts[1])) + 1}\n")'
```

```console
$ dksh t.dksh
mia=89
```

**Step 6.** Write to a file with `file.write(path, text)`, which replaces the file, and add
to the end with `file.append(path, text)`:

```text
cat > t.dksh <<< 'file.write("out.txt", "one\n")
file.append("out.txt", "two\n")'
```

```console
$ dksh t.dksh
$ cat out.txt
one
two
```

**Step 7.** Choose the source. `isFile(name)` tells you if a path is a regular file, so a
script can refuse bad input with a clear message:

```text
var source = "-"
if (len(args) == 1) {
  source = args[0]
  if (!isFile(source)) {
    print("${source}: not a file\n")
    exit(1)
  }
}
for (line in file.lines(source)) { ... }
```

## Your task

Write `scores.dksh`. It reads scores, one per line, written `name,score`:

1. With no argument it reads standard input. With one argument it reads that file
   instead. With more than one it writes `usage: scores [FILE]` on standard error,
   prints nothing on standard output, and exits with status 2.
2. If the single argument is not a regular file (missing, or a folder), print
   `NAME: not a file` and exit with status 1.
3. Ignore blank lines and lines whose first character, after trimming, is `#`.
   Remove spaces around the name and around the score. A last line with no line
   break still counts.
4. For each remaining line print `NAME: SCORE`.
5. Then print `count: N`, `average: A` (the sum divided by the count, as a whole
   number) and `best: NAME (SCORE)`. If several are tied for best, the first wins.
6. If no lines were left, print `no scores` instead of the summary and exit with
   status 1.

Test: `printf 'ada,90\nbob,72\n' | dksh scores.dksh` and `dksh scores.dksh scores.csv`.

## If something goes wrong

- **It waits and does nothing.** With no argument it is reading from your keyboard. Type
  lines and finish with Ctrl-D, or pipe something in.
- **"index 1 out of range".** A line had no comma. The data in this task is
  always in the form `name,score`, but real data is not; later lessons show how to
  recover from such errors.
- **"cannot convert ... to int".** The score has spaces or other text. Trim first.
- **The comment line is printed as a score.** Test for `#` after trimming.
- **The average is a fraction.** `total / count` of two whole numbers is whole division.
- **`best:` shows the last tie, not the first.** Compare with `>` and not `>=`.
- **Nothing is printed for a file name.** Use `file.lines(source)` with `source` set to the
  argument, not to `"-"`.

## How to know it worked

`dksh scores.dksh scores.csv` prints `mia: 88`, `noah: 92`, `zoe: 92`, `count: 3`,
`average: 90` and `best: noah (92)`.

## Going further

A Bash script reads input with `read` in a `while read line; do ... done` loop, and
splits text with `IFS`. The Bash lessons come separately. `dksh` also offers `json.parse`
and similar helpers for structured files; DKSH's own help describes them.
