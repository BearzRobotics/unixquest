# Wildcards

## What you will learn

- How one short pattern can stand for many file names.
- That the shell, not the command, expands the pattern.

## Before you start

Finish "Meet the terminal". You should know `ls`, `echo`, and how `>` sends
output into a file.

## Words you will meet

- **Wildcard** (or **glob**): a special character in a name that matches other
  characters. The shell replaces the whole pattern with the matching names.
- **Pattern**: a name with wildcards in it, such as `fruit-*`.
- **Expand**: to replace a pattern with the list of names it matches.

## Background

Typing every file name is slow. A wildcard is shorthand:

- `*` matches any run of characters, including none.
- `?` matches exactly one character.
- `[bc]` matches one character from the set between the brackets.

The important surprise: **the shell expands the pattern before the command
runs.** The command never sees the wildcard, only the finished list.

```text
you type:     ls fruit-*
shell turns:  ls fruit-apple.txt fruit-banana.txt fruit-cherry.txt
ls receives:  three file names
```

Names are matched in alphabetical order. A wildcard does not match hidden files
(names starting with a dot).

## Walkthrough

Practise in a separate folder so your lab stays tidy.

**Step 1.** Make three practice files:

```console
$ mkdir demo
$ cd demo
$ touch box-1.txt box-2.txt cat.txt
```

**Step 2.** Ask `echo` to print `box-*`. The shell expands it first, so `echo`
just prints what it was given:

```console
$ echo box-*
box-1.txt box-2.txt
```

**Step 3.** Use `?` to match exactly one character:

```console
$ echo box-?.txt
box-1.txt box-2.txt
```

**Step 4.** Use `[ ]` to match a choice of first letters:

```console
$ echo [bc]*
box-1.txt box-2.txt cat.txt
```

**Step 5.** `ls` also receives the expanded names. `-1` prints one per line:

```console
$ ls -1 box-*
box-1.txt
box-2.txt
$ cd ..
```

## Your task

Your lab holds several files. Some start with `fruit-`, one starts with
`vegetable-`, and one is a log.

1. Run `ls -1` to see them.
2. Use a pattern to list **only** the files that start with `fruit-`, one per
   line, and save that listing in `list.txt`.
3. Use `echo` with the same pattern to show the expansion on one line, and save
   that line in `expanded.txt`.
4. Check both files with `cat`.

Then validate. Both files are compared exactly.

## If something goes wrong

- **`list.txt` contains every file.** You forgot the pattern. Run `ls` with a
  pattern, then `>`.
- **The pattern is not expanded.** Quotes switch wildcards off. `ls "fruit-*"`
  looks for a file whose name is literally `fruit-*`.
- **An error about no matches.** The shells differ: Bash passes the pattern on
  unchanged and `ls` then complains that no such file exists, while DKSH stops
  with a "no matches for glob pattern" error. Either way, check the spelling.
- **The listing appears on one line.** On a plain screen, `ls` may use columns.
  When its output goes into a file it prints one name per line, so the saved
  `list.txt` is right even if the screen looks different.

## How to know it worked

`cat list.txt` shows three names, one per line. `cat expanded.txt` shows the
same three names on one line, separated by spaces.

## Going further

You can combine wildcards: `fruit-*.txt` matches names that start with `fruit-`
and end with `.txt`. `man 7 glob` explains pattern rules where manual pages are
installed.
