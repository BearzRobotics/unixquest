# Sort out a messy folder

## What you will learn

- How to tell moving from copying by what is left behind.
- How to move several files at once, and how to rename.
- How to check your work by looking at what is gone.

## Before you start

Finish "Tidy the inbox". You should know `cp`, `mv`, `rm` and `ls -1`.

## Words you will meet

- **Move**: the file ends up somewhere else and is gone from where it was.
- **Rename**: a move to a new name in the same folder.
- **Original**: the file you started with. A copy leaves it behind; a move does not.
- **Wildcard**: a pattern such as `*.tmp` that stands for many names. Not needed
  here, but you will meet it later.

## Background

Tidying a folder is mostly three actions. Look at what each one leaves behind:

```text
before:      a.txt                  docs/ (empty)
cp a.txt docs/    a.txt   docs/a.txt     <- two files
mv a.txt docs/            docs/a.txt     <- one file, new place
rm a.txt                                 <- no file
```

Screen-reader description: after a copy there are two files, after a move there
is one file in a new place, and after `rm` there is none.

You check a tidy-up by looking at both places: the new place should have the file
and the old place should not.

## Walkthrough

Practise with made-up files named `pen.txt`, `cup.txt` and `junk.txt`, and a
folder named `drawer`. Do it inside a scratch folder called `desk`, so that the
real task files stay out of the way.

**Step 1.** Make the scratch folder, go into it with `cd`, and create the
practice files:

```console
$ mkdir desk
$ cd desk
$ mkdir drawer
$ echo pen > pen.txt
$ echo cup > cup.txt
$ echo junk > junk.txt
```

**Step 2.** Move one file into the folder, then look at both places:

```console
$ mv pen.txt drawer/
$ ls -1 drawer
pen.txt
$ ls -1
cup.txt
drawer
junk.txt
```

`pen.txt` is in `drawer` and no longer in the top folder.

**Step 3.** Rename a file by moving it to a new name:

```console
$ mv cup.txt mug.txt
$ cat mug.txt
cup
```

**Step 4.** Remove the file you do not want:

```console
$ rm junk.txt
$ ls -1
drawer
mug.txt
```

**Step 5.** Go back up to where the task files are:

```console
$ cd ..
```

## Your task

The top folder is messy. Tidy it:

1. Move `invoice-march.txt` and `invoice-april.txt` into the folder `docs`.
2. Rename `draft.txt` to `final.txt`.
3. Delete `scratch.tmp`.
4. Leave `photos.txt` where it is.

Then validate. The trainer checks that each file is in its new place **and** gone
from its old place, so copying without removing the original is not enough.

## If something goes wrong

- **Two copies of an invoice.** You used `cp`. Remove the extra one in the top
  folder with `rm`.
- **"No such file or directory".** The name is mistyped. Run `ls -1` and compare.
- **An invoice is missing from both places.** You removed or overwrote it. Reset
  the lab; completed lessons are kept.
- **`draft.txt` is inside `docs`.** You gave `mv` a folder as the destination. The
  destination `final.txt` is a new name, not a folder.
- **You moved `photos.txt`.** Move it back with `mv docs/photos.txt .` (the dot
  means "here"), or reset.

## How to know it worked

`ls -1` prints `docs`, `final.txt` and `photos.txt`. `ls -1 docs` prints the two
invoices.

## Going further

`mv` replaces an existing file with the same name without asking; `mv -i` asks
first. `rm -i` asks before each deletion, which is a good habit on a real system.
The commands are programs, so they behave the same in Bash and DKSH. `man mv` and
`man rm` give the manuals where installed.
