# Pipes and redirection

## What you will learn

- How to pick out only the lines you want from a file, with `grep`.
- How to save a command's output in a file, and how to count lines.
- How to connect two commands so one feeds the other, with a pipe.

## Before you start

Finish "Meet the terminal". You should know `cat`, `echo` and `>`.

## Words you will meet

- **Output**: what a command prints.
- **Redirection**: sending output (or input) somewhere other than the screen.
  `>` sends output to a file and replaces it; `>>` adds to the end of a file.
- **Pipe** (`|`): connects the output of one command to the input of the next.
- **Log**: a file where a program records what happened, one line per event.
- **Pattern**: the text you are looking for.
- **Case-sensitive**: capital and small letters count as different. `ERROR` is
  not the same as `error`.

## Background

Every command has an input and an output. By default the output goes to your
screen. You can send it elsewhere:

```text
                    > file                       | next command
 command  ------------------>  file     command ----------------> next command
 (prints)    saves output               prints      next reads that output
```

Screen-reader description: with `>` a command's output goes into a file; with
`|` it goes straight into the next command as that command's input.

`grep PATTERN FILE` prints only the lines of FILE that contain PATTERN.
`wc -l` counts the lines it receives ("word count, lines").

## Walkthrough

You will search a log of a made-up service. Your lab file is `service.log`; look
at the first lines to see its shape.

**Step 1.** Print the lines that contain the word `WARN`. These examples use
`WARN`; your task uses a different word.

```console
$ grep WARN service.log
2026-03-01 08:03:10 WARN  retrying in 5 seconds
2026-03-01 08:16:00 WARN  cleaning temporary files
```

**Step 2.** Count matching lines with `-c`:

```console
$ grep -c WARN service.log
2
```

**Step 3.** Save the matching lines in a file. Nothing prints, because the output
went into the file:

```console
$ grep WARN service.log > warnings.txt
$ cat warnings.txt
2026-03-01 08:03:10 WARN  retrying in 5 seconds
2026-03-01 08:16:00 WARN  cleaning temporary files
```

**Step 4.** Use a pipe to count them another way. `grep` finds the lines and
`wc -l` counts what it receives:

```console
$ grep WARN service.log | wc -l
2
```

**Step 5.** `grep` is case-sensitive. The word `error` in lower case is a
different pattern from `ERROR`:

```console
$ grep -c error service.log
1
```

## Your task

The log has lines marked `INFO`, `WARN` and `ERROR`.

1. Run `cat service.log` to read the log.
2. Save only the lines that contain `ERROR`, in their original order, in
   `errors.txt`.
3. Save the number of `ERROR` lines in `count.txt`. It must contain a single
   number.
4. Check both with `cat`.

Then validate. Both files are compared exactly.

## If something goes wrong

- **`errors.txt` has nothing in it.** Check the spelling and capital letters of
  `ERROR`; `grep` is case-sensitive.
- **`errors.txt` has a line that is not an error.** You probably used `grep -i`,
  which ignores case and so also matches a harmless line that says "no error
  found". Use `grep ERROR`.
- **The lines appear twice.** You used `>>` twice. Use a single `>` to start the
  file again.
- **Nothing is saved.** You forgot `>`; the result only appeared on the screen.
- **The count has extra spaces.** Some systems pad the output of `wc -l`. Use
  `grep -c` instead, which prints a plain number.
- **You want to start over.** Use the trainer's reset.

## How to know it worked

`cat errors.txt` shows exactly three lines, all with `ERROR`, and `cat count.txt`
shows `3`.

## Going further

`tee` copies its input to a file and also passes it on, so
`grep ERROR service.log | tee errors.txt | wc -l > count.txt` does the whole task
in one line. `man grep` and `man wc` give the manuals where installed.
