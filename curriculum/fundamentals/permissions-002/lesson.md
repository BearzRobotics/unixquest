# Fix four modes

## What you will learn

- How to read the nine permission letters and the numbers behind them.
- Two ways to change permissions: numbers (`chmod 640`) and letters
  (`chmod o-r`).
- How to decide who should be allowed to do what.

## Before you start

Finish "Protect the secret". You should have used `chmod 600` and `ls -l`.

## Words you will meet

- **Mode**: the permissions on a file, such as `0640`.
- **Owner / group / others**: three classes of people. The letters for them are
  `u` (user, the owner), `g` (group) and `o` (others). `a` means all three.
- **Read, write, execute**: `r`, `w`, `x`. Read lets you see the contents,
  write lets you change it, and execute lets you run the file as a program.
- **Script**: a text file of commands that can be run as a program.
- **Umask**: a system setting that decides the default permissions of new files.

## Background

Each class gets three bits: read = 4, write = 2, execute = 1. Add the bits you
want for each class, and write the three digits in order owner, group, others.

```text
 mode 0755 = rwx r-x r-x    owner 7 (4+2+1)   group 5 (4+1)   others 5 (4+1)
 mode 0664 = rw- rw- r--    owner 6 (4+2)     group 6 (4+2)   others 4
 mode 0640 = rw- r-- ---    owner 6           group 4         others 0
 mode 0600 = rw- --- ---    owner 6           group 0         others 0
```

Screen-reader description: three digits, one each for owner, group and others.
Seven means read, write and execute; six means read and write; five means read
and execute; four means read only; zero means nothing.

A good rule: give each class only the permissions it needs. A script that
everyone runs needs execute for everyone. A private key should be readable by
its owner only. A shared notes file may be writable by the group but not by
strangers.

## Walkthrough

Practise on a file called `tool.sh` that you make yourself.

**Step 1.** Create a file and show its permissions (only the first ten
characters of the long listing):

```console
$ touch tool.sh
$ ls -l tool.sh | cut -c 1-10
-rw-r--r--
```

**Step 2.** Numbers: `750` means owner 7 (rwx), group 5 (r-x), others 0:

```console
$ chmod 750 tool.sh
$ ls -l tool.sh | cut -c 1-10
-rwxr-x---
```

**Step 3.** Letters change only what you name. `o+r` adds read for others:

```console
$ chmod o+r tool.sh
$ ls -l tool.sh | cut -c 1-10
-rwxr-xr--
```

**Step 4.** `go-rx` removes read and execute from group and others in one go:

```console
$ chmod go-rx tool.sh
$ ls -l tool.sh | cut -c 1-10
-rwx------
```

**Step 5.** `u=rw,go=` sets exactly: owner read/write, nothing for the rest:

```console
$ chmod u=rw,go= tool.sh
$ ls -l tool.sh | cut -c 1-10
-rw-------
```

## Your task

Four fictional files need their permissions set. Run `ls -l` first to see where
each one starts.

| File | Target mode | Meaning |
| --- | --- | --- |
| `run.sh` | 0755 | owner may change it; everyone may read and run it |
| `shared.txt` | 0664 | owner and group may edit it; others may only read it |
| `private.key` | 0600 | owner only |
| `report.txt` | 0640 | owner edits it; group may read it; others get nothing |

Change each file, then run `ls -l` again and compare. Use numbers, letters, or a
mix. Then validate; the trainer checks each file's mode.

## If something goes wrong

- **A mode is wrong.** Run `chmod` again. Modes can be changed any number of
  times.
- **`chmod +x` gives a different result than expected.** Without `u`, `g`, `o`
  or `a`, the result depends on the umask. Write `a+x` or a number when the
  exact result matters.
- **You set everything to `777`.** That lets anyone change the file. It is almost
  never right. Fix each file to its target.
- **You changed the wrong file.** Check the name before pressing Enter, then
  correct it with `chmod`.
- **You want to start over.** Use the trainer's reset.

## How to know it worked

`ls -l` shows `-rwxr-xr-x` for `run.sh`, `-rw-rw-r--` for `shared.txt`,
`-rw-------` for `private.key` and `-rw-r-----` for `report.txt`. The trainer
reports four objectives passed.

## Going further

Directories use the same bits with different meanings, covered in a later
lesson. `man chmod` documents every form where manual pages are installed. Some
systems add a `.` or `+` after the mode in `ls -l`; that marks extra security
information and is not a permission.
