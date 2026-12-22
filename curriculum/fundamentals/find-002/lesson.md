# Find by type, size and action

## What you will learn

- How to ask `find` for only files (`-type f`) or only folders (`-type d`).
- How to find by size with `-size`, and why a unit letter such as `c` matters.
- How to run a command on every match with `-exec ... {} +`.
- How to combine tests, limit the depth, and put the answers in order with `sort`.
- Why `find` prints its results in no particular order.

## Before you start

Finish "Find the missing log" and "Pipes and redirection". You need `find -name`, `sort`,
`wc -l`, `grep` and `>`.

## Words you will meet

- **Test** (also called an expression): a condition that `find` checks for each item, such
  as `-name '*.c'` or `-type d`.
- **Action**: what `find` does with each match. The default is to print the path; `-exec`
  runs a command instead.
- **Regular file**: an ordinary file, as opposed to a folder or a link.
- **Depth**: how many folders down from the starting point an item is.
- **Byte**: the unit of file size. The letter `c` in `-size +100c` means bytes.

## Background

`find` walks through a folder and everything below it, and for each item checks the tests
you wrote. Items that pass all of them are printed (or handed to an action):

```text
find project  -type f  -size +100c
      |          |         |
      |          |         +-- bigger than 100 bytes
      |          +------------ regular files only
      +----------------------- start here and go down
```

Screen-reader description: `find` starts in the folder `project` and visits everything
below it. It keeps only regular files, then only those larger than 100 bytes, and prints
each one's path.

Tests are joined by an implied "and": all of them must be true. Paths come out in the order
the file system stores them, which is **not alphabetical** and can differ between
computers. Whenever order matters, add `| sort`.

Sizes: `-size +100c` means *more than* 100 bytes, `-size -100c` *less than*, and `-size
100c` *exactly*. Without the `c`, the number counts 512-byte blocks, and `k` counts kilobytes,
rounded up. When in doubt, use `c`.

## Walkthrough

The lab has a folder `project` with source files, documents, logs and an empty `build`
folder. Look at it with `find project | sort`.

**Step 1.** Everything below `project`, in order:

```console
$ find project | sort
project
project/README.md
project/build
project/docs
project/docs/guide.txt
project/docs/old
project/docs/old/notes.txt
project/logs
project/logs/app.log
project/logs/db.log
project/src
project/src/main.c
project/src/util.c
project/src/util.h
```

**Step 2.** Only folders, then only regular files. `-type d` is for directories (folders), `-type
f` for files:

```console
$ find project -type d | sort
project
project/build
project/docs
project/docs/old
project/logs
project/src
$ find project -type f | wc -l
8
```

**Step 3.** By name, with a pattern in quotes so that the shell does not expand it first. The
test `-name '*.c'` matches the last part of the path:

```console
$ find project -name '*.c' | sort
project/src/main.c
project/src/util.c
```

**Step 4.** By size. Files with more than 100 bytes:

```console
$ find project -type f -size +100c | sort
project/docs/guide.txt
project/logs/app.log
project/src/main.c
```

**Step 5.** Combine tests. They are "and" by default; `-o` means "or" and needs parentheses
(quoted, so the shell leaves them alone); `!` negates:

```console
$ find project -type f \( -name '*.c' -o -name '*.h' \) | sort
project/src/main.c
project/src/util.c
project/src/util.h
$ find project -type f ! -name '*.c' -size +100c | sort
project/docs/guide.txt
project/logs/app.log
```

**Step 6.** Limit how deep `find` looks. `-maxdepth 1` stays in the starting folder; `-mindepth 1`
leaves out the starting folder itself:

```console
$ find project -mindepth 1 -maxdepth 1 | sort
project/README.md
project/build
project/docs
project/logs
project/src
```

**Step 7.** Run a command on the matches with `-exec`. `{}` stands for the matches and the
closing `+` means "pass as many as fit to one command". Here `grep -l` prints only the names
of files that contain `ERROR`:

```console
$ find project -name '*.log' -exec grep -l ERROR {} +
project/logs/app.log
```

(A `;` instead of `+` runs the command once per match; it must be written `\;` so the
shell does not take it.)

## Your task

Using `find`, make these files in the lab's top folder:

1. `sources.txt`: the paths of all the `.c` files under `project`, in alphabetical order.
2. `big.txt`: the paths of the regular files **bigger than 100 bytes**, in alphabetical
   order.
3. `folders.txt`: the paths of `project` and every folder inside it, in alphabetical order.
4. `errors.txt`: the path of the `.log` file that contains the word `ERROR`, found with
   `find ... -exec grep -l ERROR {} +`.
5. `count.txt`: how many regular files there are under `project`.

Look at each file with `cat` before you validate.

## If something goes wrong

- **The order is odd.** `find` does not sort. End the pipeline with `| sort`.
- **`find: paths must precede expression`.** Put the start folder first, before any test:
  `find project -name ...`, not `find -name ... project`.
- **A pattern matches nothing, or an error about "too many arguments".** The shell expanded
  `*.c` before `find` saw it. Quote it: `'*.c'`.
- **`big.txt` includes folders.** A folder has a size too. Add `-type f`.
- **The size test seems off by a lot.** `-size +100` (no letter) counts 512-byte blocks.
  Write `-size +100c`.
- **"missing argument to -exec".** The command must end with `+` or `\;`, and `{}` is
  required.
- **The count is 9 or more.** `-type f` counts files; without it, folders are counted too.

## How to know it worked

`cat sources.txt` shows two `.c` paths, `cat errors.txt` shows `project/logs/app.log`,
and `cat count.txt` shows `8`.

## Going further

`-mtime -1` finds files changed in the last day, `-newer FILE` finds files newer than another,
`-empty` finds empty files and folders, and `-delete` removes what it finds (dangerous:
run the same `find` without `-delete` first). With names that may contain spaces or odd
characters, `find ... -print0 | xargs -0 ...` is safe, where plain `xargs` is not. DKSH
has `file.list` and `path.stat` for the same jobs inside scripts.
