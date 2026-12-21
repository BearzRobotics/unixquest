# Tidy the inbox

## What you will learn

- How to copy a file with `cp`, and why the original stays.
- How to move or rename a file with `mv`.
- How to remove a file with `rm`, and why you must check first.

## Before you start

Finish "Where am I?". You should know how to make a folder with `mkdir`, move
into it with `cd`, and list files with `ls -1`.

## Words you will meet

- **Copy**: a second file with the same contents. The first one is untouched.
- **Move**: change where a file is kept. The file is no longer at the old place.
- **Rename**: change a file's name. A rename is a move within the same folder.
- **Remove**: delete a file. On most systems there is no recycle bin.
- **Source and destination**: the file you start from, and the place or name
  you want to end up with. Commands list them in that order.

## Background

Three small commands do most of the tidying in a terminal. They all read the
same way: command, source, destination.

```text
cp  old.txt  new.txt     copy:   old.txt stays, new.txt appears
mv  old.txt  new.txt     move:   old.txt is gone, new.txt appears
rm  old.txt              remove: old.txt is gone, nothing appears
```

Screen-reader description: with `cp` you end with two files, with `mv` you end
with one file under a new name or place, and with `rm` you end with none.

`rm` is different from the other two. It does not ask, and it does not move the
file to a bin. Read the name twice before you press Enter. Everything here
happens in a practice lab, where nothing real can be lost.

## Walkthrough

Practise with a made-up file called `fruit.txt` and a folder called `shelf`.

**Step 1.** Create the folder and a file with one line in it:

```console
$ mkdir shelf
$ echo apple > fruit.txt
```

Neither command prints anything. No news is good news.

**Step 2.** Copy the file into the folder. The name after the folder is the new
name:

```console
$ cp fruit.txt shelf/fruit-copy.txt
$ ls -1 shelf
fruit-copy.txt
```

The original `fruit.txt` is still where it was.

**Step 3.** Rename the copy by moving it to a new name in the same folder:

```console
$ mv shelf/fruit-copy.txt shelf/pear.txt
$ ls -1 shelf
pear.txt
```

**Step 4.** Check that the contents travelled with the name:

```console
$ cat shelf/pear.txt
apple
```

**Step 5.** Remove the file. Then list the folder: it prints nothing, because
it is empty:

```console
$ rm shelf/pear.txt
$ ls -1 shelf
```

## Your task

The folder `inbox` holds four files. Tidy it:

1. Run `ls -1 inbox` to see the files.
2. Make a folder called `archive`.
3. Move `inbox/report-draft.txt` into `archive`, with the new name
   `report-final.txt`.
4. Copy `inbox/notes.txt` into `archive`, keeping the name `notes.txt`. The
   original must stay in the inbox.
5. Remove the two files that end in `.tmp`.
6. Save the list of what is left in `inbox` with `ls -1 inbox > inbox-list.txt`.

Then validate. The trainer checks the files in `archive` and the contents of
`inbox-list.txt`. If the inbox still holds a file it should not, the list will
say so.

## If something goes wrong

- **"No such file or directory" from `mv` or `cp`.** The source name is
  mistyped, or the destination folder does not exist yet. Run `ls -1 inbox`
  and `ls -1`, and make `archive` first.
- **The report became a file called `archive`.** You ran
  `mv inbox/report-draft.txt archive` before the folder `archive` existed, so
  the move was a rename. Use Reset in the lab menu and start again, making the
  folder first.
- **You removed the wrong file.** There is no undo. Use Reset in the lab menu
  to start again; completed lessons are kept.
- **`inbox-list.txt` is out of date.** Fix the inbox, then run the `ls -1 inbox
  > inbox-list.txt` line again. It replaces the old list.

## How to know it worked

`ls -1 inbox` prints only `notes.txt`. `ls -1 archive` prints `notes.txt` and
`report-final.txt`. `cat inbox-list.txt` prints `notes.txt`.

## Going further

`cp -r` copies a folder and everything in it, and `rm -r` removes one. Both are
powerful; use them only when you know what is inside. `mv` works on folders
without any option. `man cp`, `man mv` and `man rm` give the manuals where
installed. The words `cp`, `mv` and `rm` behave the same in Bash and DKSH
because they are programs, not part of either shell.
