# Mission: the misplaced log

## Your briefing

You are the new junior operator. The nightly backup on the server `server` failed this morning. The
monitoring screen only says "no log found in /var/log". Someone thinks the job wrote its log to
the wrong place. Your senior colleague gave you the keys to a practice copy of the server in the
lab and said: "Find the log, and put it where it belongs."

A mission is a story with symptoms and no step-by-step instructions. You choose the tools. Every
tool you learned so far may help, and several different ways are right. Nothing is timed.

## What you will learn

- How to find a file by what is *inside* it, not by its name.
- How to move a file to the place where it belongs.
- How to solve a problem with a short story and no instructions.

## Words you will meet

- **Mission**: a lesson told as a story. You get symptoms and clues, and choose your own tools.
- **Log**: a file where a program writes what it did.
- **Recursive search**: looking inside a folder and every folder below it (`grep -r`).

## Walkthrough

A practice example with other names. Suppose a log with the text `job=cleanup` is lost somewhere in
a folder `shop`. You would run these commands (they are shown, not run for you):

```text
grep -rl job=cleanup shop
mv shop/tmp/x.log shop/logs/cleanup.log
```

The first command prints the names of the files that contain the text. The second moves the file
that it found into the right folder with the right name.

## What you know

- The server's folders are in `server` in your lab: `server/var/log`, `server/var/spool`,
  `server/home`, `server/tmp` and `server/etc`.
- The nightly job writes lines that contain the text `job=nightly`.
- Logs belong in `server/var/log`. The right name for this one is `nightly.log`.

## Your task

1. Find the file that contains `job=nightly`.
2. Move it (do not copy it) to `server/var/log/nightly.log`.
3. Leave every other file where it is.

## Where to look

You do not need all of these. Pick the tools you like:

- `find server -name '*.log'` lists log files.
- `grep -r job=nightly server` searches the contents of every file below `server`.
- `grep -rl TEXT DIR` prints only the names of the files that match.
- `mv OLD NEW` moves or renames.

Be careful: `job=weekly` is a different job, and logs can have the same kind of name.

## If something goes wrong

- **Nothing is found.** `grep -r` needs a folder to search: `grep -r job=nightly server`.
- **Two files match.** Read both with `cat` and choose the one with `job=nightly`.
- **The old file is still there.** You copied it. Use `mv`, or remove the old one after copying.
- **You moved the wrong file.** Use the lab reset in the menu and start again; nothing is lost.

## How to know it worked

`cat server/var/log/nightly.log` shows the failed job, and `ls server/var/spool/backup` no longer
lists it.
