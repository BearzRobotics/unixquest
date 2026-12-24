# Reading input and files

## What you will learn

- Where a script's input can come from: arguments, files and **standard input**.
- How to read a file line by line with `while IFS= read -r line; do ... done < FILE`.
- How `read` splits a line into fields (`IFS=, read -r name score`) and how it trims
  spaces.
- Why the last line of a file may need `|| [ -n "$line" ]`.
- How to write a result to a file with `>` and `>>`.

## Before you start

Finish "Functions". You need loops, `[ ]` tests, `$(( ))` and `exit`.

## Words you will meet

- **Standard input (stdin)**: the stream a program reads by default. It is the keyboard
  when you type, or whatever a pipe or `<` feeds in.
- **End of input**: the point where there is nothing more to read. `read` then returns a
  failing status, which ends a `while read` loop.
- **CSV** ("comma-separated values"): a text file in which each line holds values separated
  by commas, such as `mia,88`.
- **IFS** ("input field separator"): the characters `read` uses to cut a line into
  fields. By default these are space, tab and line break.
- **Trim**: remove spaces from both ends of a text.

## Background

Scripts get data from three places:

```text
bash scores.sh FILE                 a file named by an argument
printf '...' | bash scores.sh       a pipe feeds standard input
bash scores.sh < scores.csv         a file feeds standard input
```

Screen-reader description: the script can be told the name of a file, or it can be given
text through a pipe or through `<`, and it reads that text as standard input.

A script that works on both is more useful: it can be the first or the middle of a
pipeline, like `grep` or `sort`. Real data is also untidy. It has blank lines, comments
and stray spaces. A careful script cleans each line before using it.

## Walkthrough

The lab has `scores.csv`. Use `cat scores.csv` to see its four lines (the first is a
comment).

**Step 1.** The standard loop. `read -r line` takes one line into `line`; `IFS=` stops it
from trimming; `-r` stops it from treating backslashes specially. The `< scores.csv` at
the end feeds the whole loop:

```console
$ while IFS= read -r line; do
>   echo "[$line]"
> done < scores.csv
[# class scores]
[mia,88]
[noah,92]
[zoe,92]
```

**Step 2.** The same loop reads from a pipe:

```console
$ printf 'one\ntwo\n' | while IFS= read -r line; do
>   echo "[$line]"
> done
[one]
[two]
```

**Step 3.** A last line without a line break is *skipped* by a plain `read` loop, because
`read` reports failure when it hits the end before a line break. Test the text anyway
with `|| [ -n "$line" ]`:

```console
$ printf 'a\nb' | while IFS= read -r line; do
>   echo "[$line]"
> done
[a]
$ printf 'a\nb' | while IFS= read -r line || [ -n "$line" ]; do
>   echo "[$line]"
> done
[a]
[b]
```

**Step 4.** Trim the spaces from both ends of a line. `read` without `IFS=` does it, when
given one variable:

```console
$ line='   padded text  '
$ read -r row <<< "$line"
$ echo "[$row]"
[padded text]
```

**Step 5.** Split into fields. Set `IFS` to a comma for that one `read`. The last variable
gets whatever is left:

```console
$ IFS=, read -r name score <<< "mia,88"
$ echo "$name is $score"
mia is 88
```

**Step 6.** Skip blank and comment lines with `continue`. `[[ $row == \#* ]]` means "starts
with a `#`" (the backslash stops `#` from starting a comment):

```console
$ while IFS= read -r line; do
>   read -r row <<< "$line"
>   if [ -z "$row" ] || [[ $row == \#* ]]; then
>     continue
>   fi
>   echo "data: $row"
> done < scores.csv
data: mia,88
data: noah,92
data: zoe,92
```

**Step 7.** Write to a file: `>` replaces it, `>>` adds to the end:

```console
$ echo one > out.txt
$ echo two >> out.txt
$ cat out.txt
one
two
```

**Step 8.** Choose the source. `-f` tests for a regular file; `/dev/stdin` names standard
input, so the same loop can read from either:

```text
source=/dev/stdin
if [ "$#" -eq 1 ]; then
  source=$1
  [ -f "$source" ] || {
    echo "$source: not a file"
    exit 1
  }
fi
while IFS= read -r line || [ -n "$line" ]; do ... done < "$source"
```

## Your task

Write `scores.sh`. It reads scores, one per line, written `name,score`:

1. With no argument it reads standard input. With one argument it reads that file
   instead. With more than one it writes `usage: scores [FILE]` on standard error, prints
   nothing on standard output, and exits with status 2.
2. If the single argument is not a regular file (missing, or a folder), print
   `NAME: not a file` and exit with status 1.
3. Ignore blank lines (even ones with only spaces) and lines whose first character,
   after trimming, is `#`. Remove spaces around the name and around the score. A last
   line with no line break still counts.
4. For each remaining line print `NAME: SCORE`.
5. Then print `count: N`, `average: A` (the sum divided by the count, as a whole number)
   and `best: NAME (SCORE)`. If several are tied for best, the first wins.
6. If no lines were left, print `no scores` instead of the summary and exit with
   status 1.

Test: `printf 'ada,90\nbob,72\n' | bash scores.sh` and `bash scores.sh scores.csv`.

## If something goes wrong

- **It waits and does nothing.** With no argument it is reading from your keyboard. Type
  lines and finish with Ctrl-D, or pipe something in.
- **The last line is missing.** Add `|| [ -n "$line" ]` to the `while` line.
- **"integer expression expected".** The score still has spaces or text. Trim it with
  `read -r score <<< "$score"`.
- **The comment line is counted.** Test for `#` after trimming.
- **The variables are empty after the loop.** A `while` loop at the end of a pipe runs in a
  separate process, so its variables vanish. Feed the loop with `< "$source"` instead of
  `cat file | while`.
- **The average is a fraction.** `$(( total / count ))` of two whole numbers is whole
  division.
- **`best:` shows the last tie, not the first.** Compare with `-gt`, not `-ge`.

## How to know it worked

`bash scores.sh scores.csv` prints `mia: 88`, `noah: 92`, `zoe: 92`, `count: 3`,
`average: 90` and `best: noah (92)`.

## Going further

`read -a` fills an array, `read -p` prints a prompt, and `read -t 5` gives up after five
seconds. `mapfile -t lines < FILE` loads a whole file into an array. DKSH has
`file.lines` and `input()` for the same jobs and does not need the end-of-line
workaround; see the DKSH lesson on input.
