# Sort, unique and count

## What you will learn

- How to put lines in alphabetical order with `sort`.
- How to remove repeated lines with `uniq`, and why it needs sorted input.
- How to count lines with `wc -l`, and how to chain these tools with pipes.

## Before you start

Finish "Pipes and redirection". You should be comfortable with `cat`, `>`, and
with sending one command's output into another with `|`.

## Words you will meet

- **Line**: one row of text in a file, ending at a line break.
- **Sort**: put lines in order. Here that means alphabetical order, from a to z.
- **Duplicate**: a line that appears more than once.
- **Adjacent**: next to each other. Two lines are adjacent when one follows the
  other directly.
- **Pipeline**: commands joined with `|`, where each one passes its output to the
  next.

## Background

Lots of real work is "take a list, tidy it, count it": the colours people voted
for, the names in a log, the users who logged in. Three small tools do most of
it.

- `sort FILE` prints the lines of a file in alphabetical order.
- `uniq` prints its input with **repeated neighbouring lines** collapsed into
  one. It only notices duplicates that are **adjacent**, so it normally comes
  after `sort`, which puts equal lines next to each other.
- `wc -l` counts how many lines it receives.

```text
 votes.txt     sort         uniq         wc -l
 red           blue         blue
 blue          blue         green        3
 blue    --->  green  --->  red    --->  (lines)
 green         green        (one of
 red           red          each)
 red           red
```

Screen-reader description: the sorted list groups equal lines together; `uniq`
then keeps one of each; `wc -l` counts what is left.

This lesson uses lower-case words only, so alphabetical order is the same on
every system. With capital letters or accents, sort order can differ between
systems, which is a topic for a later lesson.

## Walkthrough

You will practise on a made-up list of pets. Your task uses a different file.

**Step 1.** Build a small file, one word per line. `>>` adds to the end:

```console
$ echo dog > pets.txt
$ echo cat >> pets.txt
$ echo dog >> pets.txt
$ echo bird >> pets.txt
```

**Step 2.** Sort it. The original file is not changed; `sort` prints a sorted
copy:

```console
$ sort pets.txt
bird
cat
dog
dog
```

**Step 3.** Try `uniq` on the unsorted file. It only removes duplicates that sit
next to each other, and here the two `dog` lines are separated, so nothing is
removed:

```console
$ uniq pets.txt
dog
cat
dog
bird
```

**Step 4.** Sort first, then pipe into `uniq`. Now the duplicates are adjacent:

```console
$ sort pets.txt | uniq
bird
cat
dog
```

**Step 5.** `sort -u` does both jobs in one command:

```console
$ sort -u pets.txt
bird
cat
dog
```

**Step 6.** Add `wc -l` at the end of the pipeline to count the different pets:

```console
$ sort pets.txt | uniq | wc -l
3
```

**Step 7.** Send any of these into a file with `>`, as you did before:

```console
$ sort pets.txt > sorted-pets.txt
$ cat sorted-pets.txt
bird
cat
dog
dog
```

## Your task

The file `votes.txt` holds ten votes for a favourite colour, one per line.

1. Run `cat votes.txt` to look at it.
2. Save the votes in alphabetical order, all ten lines, in `sorted.txt`.
3. Save each colour once, in alphabetical order, in `colours.txt`.
4. Save how many different colours there are in `count.txt`. It must contain a
   single number.
5. Check the three files with `cat`.

Then validate. Each file is compared exactly.

## If something goes wrong

- **`colours.txt` still has repeats.** You probably ran `uniq` on the unsorted
  file. Sort first: `sort votes.txt | uniq`.
- **The count is 10, not 4.** You counted the original list. Count the list of
  different colours: `sort votes.txt | uniq | wc -l`.
- **The count has spaces before the number.** Some systems pad the output of
  `wc -l`. `cat count.txt` should show only `4`. If yours has spaces, count with
  `grep -c ''` instead, which prints a plain number: `sort -u votes.txt | grep -c '' > count.txt`.
- **A file is empty.** You forgot the name before `>`, or redirected the wrong
  command. Run the command without `>` first to see what it prints.
- **A file has too many lines.** Use a single `>`, not `>>`; `>>` adds to a file.
- **You want to start over.** Use the trainer's reset.

## How to know it worked

`cat sorted.txt` shows ten lines grouped by colour. `cat colours.txt` shows four
lines: blue, green, red, yellow. `cat count.txt` shows `4`.

## Going further

`uniq -c` counts how often each line repeats; its output spacing differs between
systems, so this lesson does not check it. `sort -r` reverses the order and
`sort -n` sorts numbers. `man sort` and `man uniq` give the manuals where they
are installed.
