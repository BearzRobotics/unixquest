# Folders: make, remove and protect

## What you will learn

- How to make a folder, and several nested folders at once.
- How to remove a folder safely, and why `rmdir` refuses some folders.
- What the permissions on a folder mean, and how to change them.

## Before you start

Finish "Tidy the inbox". You should know `cp`, `mv`, `rm`, `ls -1` and what a
permission mode such as `0600` looks like.

## Words you will meet

- **Folder** (also called a **directory**): a place that holds files and other
  folders.
- **Empty folder**: a folder with nothing in it.
- **Parent**: the folder that holds another one. In `reports/2026`, `reports` is
  the parent of `2026`.
- **Enter a folder**: use `cd` on it, or reach a file inside it by name. A folder
  needs the *execute* permission (`x`) for this.
- **Mode**: the permission numbers, such as `0750`.

## Background

A folder has the same three permission groups as a file (owner, group, others),
but the letters mean something different:

```text
r  read     list the names inside the folder
w  write    add, rename or remove names inside the folder
x  execute  enter the folder and reach what is inside by name
```

So `0700` means only the owner can look in, change and enter the folder. `0750`
gives the group read and enter, but not change. `0755` lets everyone look and
enter.

Screen-reader description: for a folder, the first digit of the mode is the
owner, then the group, then others; 7 is everything, 5 is look and enter, 0 is
nothing.

A folder that lacks `x` is closed: you cannot reach files inside it even if you
know their names. A folder that lacks `r` but has `x` hides its listing, but
files can still be reached by name.

## Walkthrough

Practise with made-up folders called `crate` and `vault`.

**Step 1.** Make a folder, then two nested ones in one go with `-p` ("parents"):

```console
$ mkdir crate
$ mkdir -p crate/a/b
$ ls -R crate
crate:
a

crate/a:
b

crate/a/b:
```

**Step 2.** Remove the innermost folder, then the one above it. `rmdir` ("remove
directory") works only on empty folders:

```console
$ rmdir crate/a/b
$ rmdir crate/a
$ ls -1 crate
```

The listing prints nothing: `crate` is empty again.

**Step 3.** Make a folder with a mode, then look at its first ten characters.
The leading `d` means "directory":

```console
$ mkdir -m 700 vault
$ ls -ld vault | cut -c 1-10
drwx------
```

**Step 4.** Change a folder's mode with `chmod`, exactly as for a file:

```console
$ chmod 750 vault
$ ls -ld vault | cut -c 1-10
drwxr-x---
```

If you try to remove a folder that has something in it, `rmdir` refuses. The
wording differs between systems, so this is a sample and not a command to run:

```text
$ rmdir shared
rmdir: failed to remove 'shared': Directory not empty
```

## Your task

1. Run `ls -1` and `ls -ld shared old-reports` to see where you start.
2. Create the folder `reports/2026`. `reports` does not exist yet.
3. Remove the empty folder `old-reports`.
4. Create a folder named `private` that only you can open (mode `0700`).
5. Change the folder `shared` so the group can read and enter it but not change
   it, and others cannot do anything (mode `0750`). Leave `shared/readme.txt`
   as it is.

Then validate. The trainer checks that the folders exist, that `old-reports` is
gone, and the modes of `private` and `shared`.

## If something goes wrong

- **"No such file or directory" from `mkdir`.** A parent folder is missing. Add
  `-p`.
- **"Directory not empty" from `rmdir`.** The folder still holds something.
  Look inside with `ls -1 FOLDER`. Remove what is inside first, or leave the
  folder alone if it was not part of the task.
- **`private` has the wrong mode.** Run `chmod 700 private` and check with
  `ls -ld private | cut -c 1-10`.
- **You removed `shared/readme.txt`.** Reset the lab; completed lessons are kept.
- **You cannot enter a folder you made.** Its mode has no `x` for you. Run
  `chmod 700 FOLDER`.

## How to know it worked

`ls -ld private shared | cut -c 1-10` prints `drwx------` and `drwxr-x---`.
`ls -1 reports` prints `2026`. `ls -1` no longer shows `old-reports`.

## Going further

`mkdir -p` also does nothing, without an error, when the folder already exists,
which makes it useful in scripts. `rm -r FOLDER` removes a folder and everything
in it with no questions: use it only when you are sure. The sticky bit and
setgid on folders are separate topics and are not used here. `man mkdir`,
`man rmdir` and `man chmod` give the manuals where installed. These commands are
programs, so they work the same in Bash and DKSH.
