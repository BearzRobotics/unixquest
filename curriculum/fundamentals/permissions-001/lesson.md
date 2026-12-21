# Protect the secret

## What you will learn

- What file permissions are, and how to read them.
- How to copy a file and make the copy private to its owner.

## Before you start

Finish "Meet the terminal". You should know `ls`, `cat` and what a file is.
No earlier permission knowledge is needed.

## Words you will meet

- **Permission**: a rule about who may read, change or run a file.
- **Owner**: the user who owns the file. In your lab, that is you.
- **Group**: a named set of users. Others are everyone else.
- **Mode**: the set of permissions on a file, written as four digits such as
  `0600`.
- **Read, write, execute**: look at the contents, change the contents, and run
  the file as a program.
- **Copy**: make a second file with the same contents, with `cp`.

## Background

Every file has three groups of permissions: for its **owner**, for its
**group**, and for **others**. Each group can allow read (`r`), write (`w`)
and execute (`x`).

Numbers make this compact. Read is 4, write is 2, execute is 1. Add them up for
each group.

```text
-rw-------     owner: rw- = 4+2 = 6
               group: --- = 0
               other: --- = 0
               mode:  0600  (the leading 0 can be ignored here)
```

Screen-reader description: the mode `0600` means the owner may read and write,
and the group and others may do nothing.

Permission bits are a basic protection. They do not hide a file's name and do
not encrypt its contents. A system administrator can still read most files.

## Walkthrough

Practise with a made-up file called `memo.txt`.

**Step 1.** Create a file and look at its permissions with `ls -l` ("long
list"). The first ten characters are the file type and the permissions; `cut`
keeps just those:

```console
$ echo hello > memo.txt
$ ls -l memo.txt | cut -c 1-10
-rw-r--r--
```

The `|` symbol (a **pipe**) hands the output of `ls -l` to `cut`, which keeps
only characters 1 to 10. You will meet pipes properly in a later lesson; here
it just trims the line so you can see the permissions.

The first character `-` means "a regular file". Then come `rw-` for the owner,
`r--` for the group and `r--` for others. So everyone may read it.

**Step 2.** Change the permissions with `chmod` ("change mode"). `600` means
owner 6 (read and write), group 0, others 0:

```console
$ chmod 600 memo.txt
$ ls -l memo.txt | cut -c 1-10
-rw-------
```

**Step 3.** Letters work too. `go-r` means "for group and others, remove read":

```console
$ chmod 644 memo.txt
$ chmod go-r memo.txt
$ ls -l memo.txt | cut -c 1-10
-rw-------
```

**Step 4.** Copy a file with `cp`:

```console
$ cp memo.txt memo-copy.txt
$ cat memo-copy.txt
hello
```

The mode of the copy may depend on system settings, so always check it.

## Your task

A fictional access note is in `note.txt`. Create a private copy.

1. Copy `note.txt` to `secret.txt`.
2. Make `secret.txt` readable and writable by its owner only (mode `0600`).
3. Check with `ls -l secret.txt` and `cat secret.txt`.

Then validate. The trainer checks that `secret.txt` exists, still holds the
note's text, and has mode `0600`. Do not edit anything outside the lab.

## If something goes wrong

- **`chmod` says no such file.** Run `ls -1` and check the spelling.
- **The mode is not `0600`.** Run `chmod 600 secret.txt` again.
- **The content is wrong.** Run `cp note.txt secret.txt` again, then set the
  mode again, because a new copy may get default permissions.
- **You changed the original by mistake.** Use the trainer's reset.

## How to know it worked

`ls -l secret.txt` shows `-rw-------` at the start of the line, and `cat
secret.txt` prints the note's text.

## Going further

Both `chmod 600 secret.txt` and `chmod u=rw,go= secret.txt` work. `man chmod`
describes every form where manual pages are installed. Directories, owners and
groups are covered in later lessons.
