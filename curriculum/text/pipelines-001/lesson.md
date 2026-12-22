# Chaining tools: pipelines, tee and xargs

## What you will learn

- How to build a longer **pipeline** from small tools, one step at a time.
- How to count how often something happens: `sort | uniq -c | sort -rn`.
- How to keep a copy of what flows through a pipe with `tee`.
- How to turn lines of text into the arguments of another command with `xargs`.
- How to work out a pipeline by building it up, checking after every `|`.

## Before you start

Finish "Search inside files", "Columns: cut, tr and sorting by a field" and "Find and
replace with sed". You should be comfortable with `grep`, `cut -d -f`, `sort`, `uniq`,
`head`, `sed 's/old/new/'`, `>` and `|`.

## Words you will meet

- **Pipeline**: commands joined with `|`; the output of each becomes the input of the next.
- **Standard input / standard output**: the stream a command reads from, and the one it
  writes to. A pipe connects the second of one command to the first of the next.
- **tee**: copies its input to a file *and* passes it on. Named after a T-shaped pipe
  fitting.
- **xargs**: reads lines and runs another command with them as arguments.
- **Frequency count**: how many times each different value occurs.

## Background

A pipeline is a way of thinking. Each tool does one small job, and you solve a big
question by joining them. The method:

```text
1. Look at the data.              head access.log
2. Take one step.                 cut -d' ' -f1 access.log
3. Look at the result.            (read it)
4. Add the next tool with |.      ... | sort
5. Repeat until the answer is right, then add > file.
```

Screen-reader description: you do not write a pipeline in one go. You run the first tool,
look at what it prints, add the next tool after a pipe, look again, and keep going until
the output is what you want. Only then do you redirect it into a file.

The log file `access.log` has one request per line: the visitor's address, the method, the
page and the status.

```text
10.0.0.1 GET /index.html 200
10.0.0.3 GET /missing 404
```

## Walkthrough

The lab has `access.log`. Look at it with `cat access.log`.

**Step 1.** Take the first column, with a space as the delimiter:

```console
$ cut -d' ' -f1 access.log
10.0.0.1
10.0.0.2
10.0.0.1
10.0.0.3
10.0.0.2
10.0.0.1
10.0.0.4
10.0.0.1
10.0.0.2
```

**Step 2.** Each address once. Sort, then drop repeated neighbours (`uniq` only sees repeats
that are next to each other, so the sort comes first):

```console
$ cut -d' ' -f1 access.log | sort | uniq
10.0.0.1
10.0.0.2
10.0.0.3
10.0.0.4
```

**Step 3.** How often does each address appear? `uniq -c` puts the count in front. Sort that
by number (`-n`) with the biggest first (`-r`), and keep the top two with `head`. The count is
padded with spaces; that is normal. (Addresses with the *same* count may come out in either
order, which is why only the top two are shown here: they have different counts.)

```console
$ cut -d' ' -f1 access.log | sort | uniq -c | sort -rn | head -n 2
      4 10.0.0.1
      3 10.0.0.2
```

**Step 4.** Only the top one: add `head -n 1`. Then strip the count and the spaces in front of
it with `sed`. `^ *[0-9]* ` means "at the start of the line: spaces, digits, one space":

```console
$ cut -d' ' -f1 access.log | sort | uniq -c | sort -rn | head -n 1 | sed 's/^ *[0-9]* //'
10.0.0.1
```

**Step 5.** `tee FILE` writes a copy into the file and still passes the lines on, so you can save
*and* look:

```console
$ grep ' 404$' access.log | tee errors.txt
10.0.0.3 GET /missing 404
10.0.0.4 GET /missing 404
$ cat errors.txt
10.0.0.3 GET /missing 404
10.0.0.4 GET /missing 404
```

The `$` in the pattern means "at the end of the line". `tee -a FILE` adds to the end of a
file instead of replacing it.

**Step 6.** Count with `grep -c`, or by ending the pipeline with `wc -l`:

```console
$ grep -c ' 404$' access.log
2
```

**Step 7.** `xargs` makes lines into arguments. By default it puts as many as fit on one command
line. `-n 1` gives the command one at a time:

```console
$ cut -d' ' -f1 access.log | sort -u | xargs echo visitors:
visitors: 10.0.0.1 10.0.0.2 10.0.0.3 10.0.0.4
$ cut -d' ' -f1 access.log | sort -u | xargs -n 1 echo host:
host: 10.0.0.1
host: 10.0.0.2
host: 10.0.0.3
host: 10.0.0.4
```

(`xargs` splits on spaces and treats quotes specially, so it is for simple names. For file
names that may contain spaces, `find -print0 | xargs -0` is the safe way.)

## Your task

Using `access.log`, make these files. Build each pipeline step by step, and finish it
with a redirection or `tee`.

1. `visitors.txt`: each visitor address once, in order.
2. `busiest.txt`: the single address with the most requests, and nothing else on the
   line.
3. `errors.txt`: the requests with status `404`, written with `tee` so that they also appear on
   the screen when you run the command. (The checker looks only at the file, so `tee` is
   practice, not something it can see. Do not match the page `/404.html`.)
4. `pages.txt`: the different pages served with status `200` (third column), once each,
   in order.
5. `hosts.txt`: one line `host: ADDRESS` for each visitor, in order, made with `xargs -n 1 echo
   host:`.

Check each file with `cat`.

## If something goes wrong

- **`uniq` leaves repeats.** The data was not sorted first. Add `sort` before `uniq`.
- **`busiest.txt` has `4 10.0.0.1` or leading spaces.** Strip them with
  `sed 's/^ *[0-9]* //'` (or `sed 's/^ *[0-9]* *//'`).
- **`errors.txt` matches lines you did not mean.** The pattern ` 404$` (space, 404, end of
  line) avoids a page named `/404`.
- **`xargs` prints everything on one line.** Add `-n 1` for one value per command.
- **A pipeline prints nothing.** Run it again with the last pipe removed, and see where
  the output disappears.
- **The file is empty.** A `>` in the middle of a pipeline sends everything into the file,
  leaving nothing for the next tool. Use `tee` in the middle and `>` only at the end.

## How to know it worked

`cat busiest.txt` shows `10.0.0.1`, `cat hosts.txt` shows four `host:` lines, and the 404
lines were printed on the screen when you made `errors.txt`.

## Going further

`sort | uniq -c | sort -rn` is the classic "top N" recipe: it answers "which is most
common?" for words, addresses, error codes. `xargs -I{} cmd {}` puts each line where `{}`
is. `find . -name '*.log' -print0 | xargs -0 grep -l ERROR` finds files safely even when
names contain spaces. `awk`, a small programming language for columns, is the next step
on systems that have it.
