# Search inside files

## What you will learn

- How to print only the lines of a file that contain a word (`grep`).
- How to ignore capital letters, invert a search and count matches.
- How to search a whole folder and list the files that match.

## Before you start

Finish "Peek at long files". You should know `>` to save output in a file and
`|` to send one command's output to another.

## Words you will meet

- **Match**: a line that contains the word you searched for.
- **Case-sensitive**: telling `Cat` and `cat` apart. `grep` is, unless asked not
  to be.
- **Recursive**: looking inside a folder, and the folders inside it, and so on.
- **Option**: an extra word starting with `-` that changes what a command does.

## Background

`grep` reads lines and prints the ones that match. It is the everyday tool for
finding a needle in a long file or in a whole folder of files.

```text
file lines  ->  grep cat  ->  only lines containing "cat"
```

Screen-reader description: lines go into `grep`, and only the lines that contain
the search word come out.

## Walkthrough

Practise with a made-up file called `pets.txt`.

**Step 1.** Create it:

```console
$ printf 'cat Tom\ndog Rex\nCat Mia\nfish Bubbles\n' > pets.txt
```

**Step 2.** Search for `cat`. Only the line with a small `c` matches:

```console
$ grep cat pets.txt
cat Tom
```

**Step 3.** Add `-i` ("ignore case") and the capital version matches too:

```console
$ grep -i cat pets.txt
cat Tom
Cat Mia
```

**Step 4.** Add `-v` ("invert") to see the lines that do **not** contain `dog`:

```console
$ grep -v dog pets.txt
cat Tom
Cat Mia
fish Bubbles
```

**Step 5.** Add `-c` ("count") to print how many lines match instead of the
lines:

```console
$ grep -c -i cat pets.txt
2
```

**Step 6.** Search a folder with `-r` ("recursive"). `-l` prints only the file
names. Sorting makes the order the same every time:

```console
$ mkdir -p zoo/small
$ printf 'owl\n' > zoo/small/a.txt
$ printf 'an owl and a cat\n' > zoo/b.txt
$ grep -rl owl zoo | sort
zoo/b.txt
zoo/small/a.txt
```

## Your task

Use `todo.txt` and the folder `notes`. Save four results:

1. Every line of `todo.txt` that mentions "urgent" in any capitals, in
   `urgent.txt`.
2. Every line of `todo.txt` that does not say "done", in `open.txt`.
3. The number of lines of `todo.txt` that say "done", and nothing else, in
   `done-count.txt`.
4. The names of the files under `notes` that mention "garlic", sorted
   alphabetically, one per line, in `garlic-files.txt`.

Then validate. Each file is compared exactly.

## If something goes wrong

- **`urgent.txt` is missing a line.** Capital letters matter. Add `-i`.
- **`done-count.txt` holds the lines, not a number.** You used `grep` without
  `-c`.
- **`garlic-files.txt` also shows the matching lines.** Add `-l` so that only
  the names are printed.
- **The names come out in a different order.** Pipe the result through `sort`.
- **`grep` seems to hang.** Without a file name it waits for typing. Press
  Ctrl-D, then run it again with the file or folder name.

## How to know it worked

`cat urgent.txt` shows two lines, `cat open.txt` shows four, `cat
done-count.txt` shows `3`, and `cat garlic-files.txt` shows three file names.

## Going further

`grep -n` adds line numbers, `grep -w` matches whole words only, and `grep -E`
allows more flexible patterns. A search word is a pattern, so characters such as
`.` and `*` have special meanings; put the word in quotes if it has spaces or
symbols. `man grep` gives the manual where installed. `grep` is a program, so it
behaves the same in Bash and DKSH. The examples were checked with `ugrep` 7.8 installed as `grep`; GNU `grep` and other
implementations can differ in small ways.
