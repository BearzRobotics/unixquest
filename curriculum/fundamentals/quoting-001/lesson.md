# Spaces in file names

## What you will learn

- Why the shell cuts what you type into separate words at spaces.
- How quotes keep a name with spaces together.

## Before you start

Finish "Your first command" and "Meet the terminal". You should know what a
command and an argument are, and how `cp` and `cat` are used.

## Words you will meet

- **Word** (shell sense): a piece of your command line between spaces. The
  first word is the command; the others are its arguments.
- **Quotes**: `"..."` (double) or `'...'` (single). They tell the shell that
  everything inside is one word, even if it contains spaces.
- **Copy**: make a second file with the same contents, with `cp`.

## Background

When you press Enter, the shell first cuts your line into words at the spaces.
This is usually what you want, but a file name that contains a space gets cut
in half.

```text
cp meeting notes.txt copy.txt        -> 3 arguments:  meeting | notes.txt | copy.txt
cp "meeting notes.txt" copy.txt      -> 2 arguments:  "meeting notes.txt" | copy.txt
```

Screen-reader description: without quotes the command receives three separate
arguments and cannot tell which is the file and which is the destination. With
quotes it receives two.

Single and double quotes both work for these names. Double quotes let the shell
still replace special things like `$HOME`; single quotes leave everything
alone. For plain names they behave the same.

## Walkthrough

You will practise with a made-up file. Your lab already holds one file with a
space in its name, which you will use in the task.

**Step 1.** Create a file whose name has a space. The quotes keep it as one
word:

```console
$ echo hello > "my list.txt"
```

**Step 2.** See the lab's files. Notice the space is just part of the name:

```console
$ ls -1
meeting notes.txt
my list.txt
```

**Step 3.** Read the file. You must quote the name again:

```console
$ cat "my list.txt"
hello
```

**Step 4.** Copy it, quoting both names. You may mix single and double quotes:

```console
$ cp "my list.txt" 'my other list.txt'
$ ls -1
meeting notes.txt
my list.txt
my other list.txt
```

## Your task

Make a copy of the file `meeting notes.txt` named `meeting notes backup.txt`.

1. Run `ls -1` and find the exact name.
2. Use `cp` with quotes around **both** names.
3. Check with `ls -1`, then `cat "meeting notes backup.txt"`.

Then validate. The copy must have the same contents as the original.

## If something goes wrong

Without quotes you may see a message like this (the wording varies by system):

```text
cp: cannot stat 'meeting': No such file or directory
```

That message means the shell passed `meeting` as a separate argument. Add
quotes around the whole name.

- **Only one pair of quotes.** The destination has spaces too; quote it as well.
- **A stray file was created.** An unquoted copy can create files named after
  the pieces. Use the trainer's reset to start clean.
- **Typing is awkward.** Press Tab after the first letters of the name; the shell
  completes it and handles the spaces for you (completion differs by shell).

## How to know it worked

`ls -1` lists both `meeting notes.txt` and `meeting notes backup.txt`, and
`cat "meeting notes backup.txt"` prints the same text as the original.

## Going further

Names with spaces are easy to type in a graphical program but awkward in a
shell, so many people avoid them. Other special characters, such as `*` and
`$`, follow additional quoting rules that later lessons cover. `man cp` gives
the manual where installed.
