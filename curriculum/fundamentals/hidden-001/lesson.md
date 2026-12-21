# Hidden files

## What you will learn

- Why `ls` does not always show every file.
- How to list hidden files, and how to read or copy them.

## Before you start

Finish "Meet the terminal" first. You should be comfortable with `ls -1`,
`cat`, `echo ... > file` and with the idea of a working directory.

## Words you will meet

- **Hidden file**: a file whose name starts with a dot, such as `.notes`. Plain
  `ls` skips it.
- **Dotfile**: another name for a hidden file.
- **Copy**: make a second file with the same contents. The command is `cp`.

## Background

Many programs keep their settings in files in your folder. If `ls` showed them
all, your folder would look messy, so Unix hides names that start with a dot.
Hiding is only for tidiness. It is **not** secret: anyone can read a hidden file
by typing its name.

```text
ls          shows:  readme.txt
ls -a       shows:  .   ..   .backup-note   readme.txt     (this lesson's lab)
```

The option `-a` means "all". The names `.` and `..` appear in every folder and
mean "this folder" and "the folder above".

Screen-reader description: `ls` omits names that begin with a dot; `ls -a`
includes them, plus two special names `.` and `..`.

## Walkthrough

Practise inside a separate folder called `demo`, so your lab stays tidy.

**Step 1.** Make a folder and a hidden file inside it. The dot is part of the
name:

```console
$ mkdir demo
$ cd demo
$ echo hello > .private
```

**Step 2.** Ask for a plain list. Nothing appears, because the only file is
hidden:

```console
$ ls -1
```

**Step 3.** Ask for all files, one per line (`-a` and `-1` together):

```console
$ ls -a -1
.
..
.private
```

**Step 4.** Read the hidden file by typing its full name, dot included:

```console
$ cat .private
hello
```

**Step 5.** Copy it. `cp` takes the file to copy, then the new name:

```console
$ cp .private visible.txt
$ ls -1
visible.txt
$ cd ..
```

(The order in which `ls -a` lists names can differ between systems.)

## Your task

Your lab folder holds one visible file and one hidden note.

1. Run `ls -1`, then `ls -a -1`, and spot the difference.
2. Read the hidden note with `cat`.
3. Make a copy of the hidden note named `found.txt`. Use `cp`, so the copy is
   exact.
4. Check with `cat found.txt`.

Then validate. The trainer checks that `found.txt` matches the note exactly.

## If something goes wrong

- **`cat` says no such file.** The name begins with a dot. Copy it from the
  `ls -a` output, dot included.
- **`ls -a` shows `.` and `..` and I do not understand them.** They are the
  current and parent folders. Ignore them here.
- **`found.txt` is wrong.** Run `cp` again; it replaces the destination.
- **You copied the wrong file.** Run `cp` again with the right name.

## How to know it worked

`cat found.txt` prints the same words as the hidden note. Validation reports
that `found.txt` exists and matches.

## Going further

A leading dot is a convention, not a security feature. The wildcard `*` does not
match hidden names; see the wildcard lesson. `man ls` explains more options.
