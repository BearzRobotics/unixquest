# Find the missing log

## What you will learn

- How to search a tree of folders for a file by name.
- How to use the result without retyping a long path.

## Before you start

Finish "Where am I?". You should know what a path is, and how `ls -R`, `cd`
and `cp` work.

## Words you will meet

- **Search**: look through folders for something. The command is `find`.
- **Exact name**: the whole file name must match, not just part of it.
- **Test**: a condition you give `find`, such as `-name incident.log`.
- **Subfolder**: a folder inside another folder.

## Background

A tree of folders can be deep, with files hidden several levels down. Opening
each folder to look is slow. `find` walks the whole tree for you and prints the
path of every match.

```text
find var -name incident.log
 |    |      |       |
 |    |      |       the name to match
 |    |      test: match by name
 |    where to start looking
 the command
```

Screen-reader description: you give `find` a starting folder and a test, and it
prints the path of every file below that folder that passes the test.

The order of `find`'s results is not guaranteed, so never depend on it.

## Walkthrough

Build a small made-up tree, then search it. Your task has a different tree.

**Step 1.** Make a nested folder and a file in it:

```console
$ mkdir -p demo/a/b
$ echo treasure > demo/a/b/target.txt
```

**Step 2.** Ask `find` to search `demo` for that exact name:

```console
$ find demo -name target.txt
demo/a/b/target.txt
```

**Step 3.** Use the result with another command. `$(...)` runs the command inside
and puts its output into the line, so you do not retype the path:

```console
$ cat $(find demo -name target.txt)
treasure
```

**Step 4.** `-name` must match the whole name. A part of a name finds nothing:

```console
$ find demo -name target
```

(No output: nothing is named exactly `target`.) To match part of a name, use a
wildcard `*` and put the pattern in quotes so the shell leaves it for `find`:

```console
$ find demo -name "tar*"
demo/a/b/target.txt
```

Be careful with wildcards: they can also match files you did not mean, such as
a backup called `target.txt.bak`. In your task, check every path `find` prints.

## Your task

A tree of log files lives under the folder `var`. Exactly one file is named
`incident.log`. Others have similar names.

1. Look around with `ls -R var`, if you like.
2. Use `find var -name incident.log` to print its path.
3. Copy that file into your working directory as `found-incident.log`.
4. Check with `cat found-incident.log`.

Then validate. The trainer checks the contents of `found-incident.log`.

## If something goes wrong

- **`find` prints several paths.** Make sure you used the whole name, not a
  pattern such as `incident*`, which also matches similar names.
- **`find` prints nothing.** Check the spelling; names are case-sensitive. Also
  check that you gave the folder `var`.
- **You copied the wrong file.** Run `cp` again with the right path; it replaces
  the copy.
- **A long path is hard to type.** Copy it from the screen with your terminal's
  copy function, or use `$(...)` as in Step 3 of the walkthrough.

## How to know it worked

`cat found-incident.log` prints a single line that starts with the word
`Incident`. Validation reports a match.

## Going further

`find` can also search by type (`-type d` finds folders) and by many other
tests. `man find` lists them where manual pages are installed.
