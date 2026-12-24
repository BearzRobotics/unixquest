# Lists and loops

## What you will learn

- What a **list** is, how to build one, and how to read an item from it.
- How to repeat work with `for` (once for each item) and `while` (as long as
  something is true).
- How to add things up as you go with a **counter** and an **accumulator**.
- How `continue` skips an item and `break` leaves a loop early.
- How to get a list of the names in a folder with `file.list`.

## Before you start

Finish "Making decisions in a script". You need `if`, `else`, comparisons,
`path.type`, `path.stat` and `exit`.

## Words you will meet

- **List**: an ordered collection of values, written `["a", "b", "c"]`. The first
  item has position 0.
- **Loop**: instructions that run again and again.
- **Iteration**: one pass through a loop.
- **Accumulator**: a variable that collects a running total, such as `total += size`.
- **Range**: a run of whole numbers, `0..5` means 0, 1, 2, 3, 4 (the end is *not*
  included).

## Background

Computers are good at doing the same thing a thousand times without getting bored. A
loop tells a script to do that. There are two kinds:

```text
for (item in LIST)          while (CONDITION)
  do something with item      do something, then check again
  next item                   stop when the condition is false
```

Screen-reader description: a `for` loop walks along a list and handles one item per
round. A `while` loop checks a question before each round and stops as soon as the
answer is no.

Use `for` when you have a collection (files, arguments, numbers 0 to 9). Use `while`
when you do not know how many rounds you need.

## Walkthrough

The lab has a folder `data` with a few files, a subfolder, and a hidden file.

**Step 1.** A list is made with square brackets. Get an item by its position, and
count them with `len`:

```console
$ print("${["red", "green", "blue"][1]} ${len(["red", "green", "blue"])}\n")
green 3
```

**Step 2.** Visit every item with `for`:

```text
cat > t.dksh <<< 'for (colour in ["red", "green", "blue"]) {
  print("I like ${colour}\n")
}'
```

```console
$ dksh t.dksh
I like red
I like green
I like blue
```

**Step 3.** A range makes numbers. It starts at the first number and stops *before*
the last:

```text
cat > t.dksh <<< 'for (i in 1..4) {
  print("${i}\n")
}'
```

```console
$ dksh t.dksh
1
2
3
```

**Step 4.** `file.list(folder)` is the list of names in a folder, sorted, including hidden
names that start with a dot. Names only, not full paths; `path.join` puts them
together:

```console
$ print("${file.list("data")}\n")
[".hidden", "a.txt", "b.log", "c.empty", "sub"]
$ print("${path.join("data", "a.txt")}\n")
data/a.txt
```

**Step 5.** Add things up. `total += size` means `total = total + size`. Start the total
at 0 before the loop:

```text
cat > t.dksh <<< 'var total = 0
for (n in [4, 5, 6]) {
  total += n
}
print("${total}\n")'
```

```console
$ dksh t.dksh
15
```

**Step 6.** `continue` jumps straight to the next item, and `break` leaves the loop:

```text
cat > t.dksh <<< 'for (n in 1..10) {
  if (n == 2) {
    continue
  }
  if (n == 5) {
    break
  }
  print("${n}\n")
}'
```

```console
$ dksh t.dksh
1
3
4
```

**Step 7.** `while` repeats while its condition is true. Change something inside, or
it never ends. `n -= 1` is `n = n - 1`:

```text
cat > t.dksh <<< 'var n = 3
while (n > 0) {
  print("${n}\n")
  n -= 1
}'
```

```console
$ dksh t.dksh
3
2
1
```

If you do forget, press Ctrl-C to stop the script. The trainer also stops any script
that runs for too long.

## Your task

Write two scripts in the lab's top folder.

**`countdown.dksh N`** counts down from `N`, one number per line, down to 1, and then
prints `liftoff`. For `3` it prints `3`, `2`, `1`, `liftoff`. For `0` or a negative
number it prints only `liftoff`. Use `int(args[0])` to get the number. With no
argument, or more than one, it writes `usage: countdown N` on standard error, prints
nothing on standard output, and exits with status 2. Use a `while` loop.

**`sizes.dksh DIR`** reports the files in a folder.

1. For every *file* directly inside `DIR` (hidden ones too, in the order `file.list`
   gives; folders are skipped) print `NAME: BYTES`, for example `a.txt: 5`.
2. Then print `total: BYTES bytes in COUNT files`, with the sum of all sizes and
   the number of files. The word `files` is always plural here, even for one file;
   scripts that compare output need a fixed wording.
3. If `DIR` is not a folder (nothing there, or it is a file), print `DIR: not a
   folder` and exit with status 1. If it does not get exactly one argument, write
   `usage: sizes DIR` on standard error, print nothing on standard output and
   exit with status 2.

Use a `for` loop over `file.list(DIR)`. The `isDir(path)` function says whether a path
is a folder. Test on `data`, `data/sub`, `none` (an empty folder) and a name that
does not exist.

## If something goes wrong

- **The countdown never ends.** The number must change inside the loop: `n -= 1`.
  Press Ctrl-C to stop it.
- **The countdown shows `0`.** The condition is `n > 0`, not `n >= 0`.
- **"cannot convert ... to int".** `int()` needs a whole number as text. The task never
  gives a word.
- **A folder appears in the list with a size.** Skip anything whose `path.type` is
  not `"file"`, with `continue`.
- **File names are missing their folder.** `file.list` returns names only; use
  `path.join(dir, name)` to make a path you can ask about.
- **The total is wrong by a lot.** Start `total` at 0 *before* the loop, not inside it.
- **Hidden files are missing.** `file.list` includes them, so something else is
  skipping them. Do not use `ls` or `*`; those hide names that start with a dot.

## How to know it worked

`dksh countdown.dksh 3` prints four lines. `dksh sizes.dksh data` prints
`.hidden: 7`, `a.txt: 5`, `b.log: 3`, `c.empty: 0` and `total: 15 bytes in 4
files`.

## Going further

Bash uses `for x in a b c; do ... done` and `while ...; do ... done`; the Bash lessons
cover those. A list can also be changed: `list.push(items, value)` adds an item at
the end, and `list.sort(items)` sorts them. A loop can walk a *map* (named values)
too; see DKSH's own help for `for (key in map)`.
