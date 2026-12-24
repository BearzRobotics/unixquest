# Lists and loops

## What you will learn

- What a **list of words** and an **array** are in Bash, and how to read an item.
- How to repeat work with `for` (once for each item) and `while` (as long as a test is
  true).
- How to add things up as you go, with arithmetic `$(( ))`.
- How `continue` skips an item and `break` leaves a loop early.
- How a **glob** such as `data/*` gives the names in a folder, and why hidden names need
  `shopt -s dotglob`.

## Before you start

Finish "Making decisions in a script". You need `if`, `[ ]` tests, `wc -c`, `exit`.

## Words you will meet

- **Loop**: instructions that run again and again.
- **Iteration**: one pass through a loop.
- **Array**: an ordered list of values held in one variable: `colours=(red green blue)`.
  The first item has position 0.
- **Accumulator**: a variable that collects a running total: `total=$((total + size))`.
- **Glob** (also wildcard): a pattern such as `*.txt` that the shell expands into the
  names that match.

## Background

Computers are good at doing the same thing a thousand times without getting bored. A
loop tells a script to do that. Two kinds:

```text
for x in LIST; do
  while TEST; do
  use $x                     do something, then test again
done                       done
```

Screen-reader description: a `for` loop walks along a list and handles one item per
round. A `while` loop runs its test before each round and stops as soon as the test
fails.

Use `for` when you have a collection (files, arguments, numbers). Use `while` when you
do not know how many rounds you need.

Arithmetic needs `$(( ))`: `n=$((n + 1))`. Inside it, variables need no dollar sign.
Without it, `n=n+1` is just the text `n+1`.

## Walkthrough

The lab has a folder `data` with a few files, a subfolder, and a hidden file.

**Step 1.** A `for` loop over words. Write the loop body between `do` and `done`:

```console
$ for colour in red green blue; do
>   echo "I like $colour"
> done
I like red
I like green
I like blue
```

**Step 2.** An array holds a list in one variable. `"${arr[1]}"` is an item, and
`"${#arr[@]}"` is how many there are, `"${arr[@]}"` is all of them:

```console
$ colours=(red green blue)
$ echo "${colours[1]} ${#colours[@]}"
green 3
$ for c in "${colours[@]}"; do
>   echo "- $c"
> done
- red
- green
- blue
```

**Step 3.** Numbers: brace expansion `{1..3}` writes the numbers from 1 to 3, both ends
included, when the ends are typed in. (`seq A B` does the same when they are variables.)

```console
$ for i in {1..3}; do
>   echo $i
> done
1
2
3
```

**Step 4.** A glob expands to the matching names, in alphabetical order. A plain `*` skips
names that start with a dot:

```console
$ echo data/*
data/a.txt data/b.log data/c.empty data/sub
```

**Step 5.** `shopt -s dotglob` makes `*` include hidden names. `nullglob` makes a pattern that
matches nothing expand to nothing, instead of staying as the text `*`:

```console
$ shopt -s dotglob nullglob
$ echo data/*
data/.hidden data/a.txt data/b.log data/c.empty data/sub
```

**Step 6.** Add things up. Start the total at 0 before the loop:

```console
$ total=0
$ for n in 4 5 6; do
>   total=$((total + n))
> done
$ echo $total
15
```

**Step 7.** `continue` jumps to the next item, `break` leaves the loop:

```console
$ for n in 1 2 3 4 5 6; do
>   if [ $n -eq 2 ]; then
>     continue
>   fi
>   if [ $n -eq 5 ]; then
>     break
>   fi
>   echo $n
> done
1
3
4
```

**Step 8.** `while` repeats while its test passes. Change something inside, or it never ends:

```console
$ n=3
$ while [ "$n" -gt 0 ]; do
>   echo $n
>   n=$((n - 1))
> done
3
2
1
```

If you forget, press Ctrl-C to stop the script. The trainer also stops any script that
runs for too long.

## Your task

Write two scripts in the lab's top folder.

**`countdown.sh N`** counts down from `N`, one number per line, down to 1, and then prints
`liftoff`. For `3` it prints `3`, `2`, `1`, `liftoff`. For `0` or a negative number it
prints only `liftoff`. With no argument, or more than one, it writes `usage: countdown N`
on standard error, prints nothing on standard output, and exits with status 2. Use a
`while` loop.

**`sizes.sh DIR`** reports the files in a folder.

1. For every *file* directly inside `DIR` (hidden ones too, in the shell's alphabetical
   order; folders are skipped) print `NAME: BYTES`, for example `a.txt: 5`.
2. Then print `total: BYTES bytes in COUNT files`, with the sum of all the sizes and the
   number of files. The word `files` is always plural here, even for one file; scripts
   that compare output need a fixed wording.
3. If `DIR` is not a folder (nothing there, or it is a file), print `DIR: not a folder`
   and exit with status 1. Without exactly one argument, write `usage: sizes DIR` on
   standard error, print nothing on standard output and exit with status 2.

Use a `for` loop over `"$dir"/*` after `shopt -s dotglob nullglob`. Get the size with
`$(wc -c < "$p")` and the name with `${p##*/}`. Test on `data`, `data/sub`, `none` (an
empty folder) and a name that does not exist. The trainer runs your script in the
plain "C" locale, where `.hidden` sorts before `a.txt`.

## If something goes wrong

- **The countdown never ends.** The number must change inside the loop: `n=$((n - 1))`.
  Press Ctrl-C to stop it.
- **The countdown shows `0`.** The test is `-gt 0`, not `-ge 0`.
- **A folder is listed with a size.** Skip anything that is not a regular file with
  `[ -f "$p" ] || continue`.
- **A line `*: ...` or an error for an empty folder.** Without `nullglob`, a pattern that
  matches nothing stays as the text `*`.
- **Hidden files are missing.** Add `shopt -s dotglob`. Do not use `ls` for this: parsing
  `ls` output breaks on odd names.
- **"integer expression expected".** `wc -c` was given the file name instead of input;
  write `wc -c < "$p"`.
- **The total is wrong by a lot.** Start `total=0` *before* the loop, not inside it.
- **Names with spaces break.** Quote: `"$dir"/*` and `"$p"`.

## How to know it worked

`bash countdown.sh 3` prints four lines. `bash sizes.sh data` prints `.hidden: 7`, `a.txt: 5`,
`b.log: 3`, `c.empty: 0` and `total: 15 bytes in 4 files`.

## Going further

Bash also has a C-style loop, `for (( i = 1; i <= n; i++ )); do ... done`, and a `select`
loop that makes a numbered menu. `read` can feed a `while` loop line by line; that is the
subject of the lesson on input. DKSH's loops, `for (x in list)`, are described in the DKSH
lessons.
