# Peek at long files

## What you will learn

- How to look at just the start of a file (`head`) or just the end (`tail`).
- How to count lines with `wc -l`.
- How to combine commands with a pipe to pick one line out of a file.

## Before you start

Finish "Pipes and redirection". You should know `>` (save output in a file)
and `|` (send one command's output to the next).

## Words you will meet

- **Line**: text up to the end of a line (the Enter key). Files are read line by
  line.
- **Head and tail**: the first lines of a file and the last lines of a file.
- **Option**: an extra word after a command, starting with `-`, that changes
  what it does. `-n 3` means "three lines".
- **Standard input**: where a command reads from when you give it no file name.
  A pipe or `<` feeds it.

## Background

Real files are often too long to read. Log files grow by a line for every thing
that happens. These commands show a small part of a file so you can see what is
going on.

```text
inventory.txt
  line 1   <- head starts here
  line 2
  ...
  line 11
  line 12  <- tail ends here
```

Screen-reader description: `head` takes lines from the top of a file and `tail`
takes lines from the bottom. Without an option each shows ten lines.

## Walkthrough

Practise with a made-up file called `rainbow.txt`.

**Step 1.** Create a file with six lines. The `printf` command turns each `\n`
into a new line:

```console
$ printf 'red\norange\nyellow\ngreen\nblue\nviolet\n' > rainbow.txt
```

**Step 2.** Show the first two lines:

```console
$ head -n 2 rainbow.txt
red
orange
```

**Step 3.** Show the last two lines:

```console
$ tail -n 2 rainbow.txt
blue
violet
```

**Step 4.** Count the lines. With `<` the file is fed in through the shell, so
`wc` prints only the number:

```console
$ wc -l < rainbow.txt
6
```

**Step 5.** Pick one line out of the middle. Take the first four lines, then
keep the last of them. That is line 4:

```console
$ head -n 4 rainbow.txt | tail -n 1
green
```

## Your task

The file `inventory.txt` lists twelve fruits and how many of each are in stock.
Save these four things:

1. The first three lines, in `first3.txt`.
2. The last two lines, in `last2.txt`.
3. The number of lines and nothing else, in `lines.txt`.
4. Line 5 only, in `fifth.txt`.

Then validate. The trainer compares the contents of each file exactly.

## If something goes wrong

- **`lines.txt` says `12 inventory.txt`.** You gave `wc` the file name. Use
  `wc -l < inventory.txt` so that it prints only the number.
- **`fifth.txt` has five lines.** `head -n 5` alone gives the first five. Add
  `| tail -n 1` to keep only the last of them.
- **A command seems to hang.** If you leave out the file name, `head`, `tail`
  and `wc` wait for you to type. Press Ctrl-D to stop, then run it again with
  the file name.
- **A file has the wrong text.** Run the command again; `>` replaces the old
  contents. Reset starts the whole lab over.

## How to know it worked

`cat first3.txt` shows three lines ending with `cherries: 30`. `cat last2.txt`
shows `mangoes: 6` and `nectarines: 14`. `cat lines.txt` shows `12`, and `cat
fifth.txt` shows `elderberries: 9`.

## Going further

`tail -f FILE` keeps showing new lines as they are added, which is how people
watch a log; press Ctrl-C to stop. `wc` also counts words (`-w`) and bytes
(`-c`). `man head`, `man tail` and `man wc` give the manuals where installed.
The commands behave the same in Bash and DKSH; they are programs, not part of
the shell. The examples were checked with GNU coreutils. The spacing of `wc` output can
differ on other systems (BSD pads the number), which is one reason the lesson
uses `<` and the checker wants exactly `12`.
