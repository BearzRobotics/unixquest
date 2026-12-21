# Where am I?

## What you will learn

- How files and folders are arranged in a tree.
- How to find out where you are, and move around.
- How to build a set of folders from a plan.

## Before you start

Finish "Meet the terminal" first. You should be able to run `ls -1` and `cat`,
and to write a file with `echo ... > file`.

## Words you will meet

- **Directory** (or **folder**): a container for files and other directories.
- **Path**: a "street address" for a file: the directories you pass through,
  separated by `/`, ending with the name. `garden/beds/tomatoes.txt` means "the
  file tomatoes.txt, in the folder beds, in the folder garden".
- **Relative path**: a path that starts from your working directory.
- **Absolute path**: a path that starts with `/`, the very top of the tree. You
  will see these, but this lesson does not need you to type them.
- **`.` and `..`**: `.` means "this directory" and `..` means "the directory
  above this one".
- **Parent**: the directory that contains another one.

## Background

Unix keeps everything in one **tree**. At the top is a folder; inside it are
files and more folders; inside those, more of both.

```text
projects/              <- a folder
  website/             <- a folder inside projects
    index.html         <- a file inside website
    css/
      style.css
  docs/
    readme.txt
```

Screen-reader description: the folder `projects` contains two folders, `website`
and `docs`. `website` contains the file `index.html` and a folder `css`, which
contains `style.css`. `docs` contains `readme.txt`.

Your shell is always "in" one folder. Commands such as `ls` and `touch` act on
that folder unless you give them a path.

## Walkthrough

Practise with a made-up garden plan. Your task has a different plan.

**Step 1.** `mkdir` ("make directory") creates a folder. With `-p` it also
creates any missing parent folders, so one command builds a whole branch:

```console
$ mkdir -p garden/beds
```

**Step 2.** `touch` creates an empty file (or just updates a file that exists):

```console
$ touch garden/beds/tomatoes.txt
```

**Step 3.** `ls -R` ("recursive") lists a folder and everything inside it:

```console
$ ls -R garden
garden:
beds

garden/beds:
tomatoes.txt
```

**Step 4.** `cd` ("change directory") moves the shell into a folder. Then the
files there can be named without the long path:

```console
$ cd garden/beds
$ ls -1
tomatoes.txt
```

**Step 5.** Go back up with `..`. Going up twice returns you to where you
started:

```console
$ cd ../..
$ ls -1
garden
plan.txt
```

The command `pwd` ("print working directory") prints the full path of where you
are. Its answer depends on the lab, so try it yourself at any time.

## Your task

The file `plan.txt` shows a folder plan. Build it:

1. Read the plan with `cat plan.txt`.
2. Create the folders `projects/website/css` and `projects/docs`.
3. Create the empty files `projects/website/index.html` and
   `projects/website/css/style.css`.
4. Create `projects/docs/readme.txt` containing exactly `Start here.` and a
   line ending.
5. Check with `ls -R projects` and compare with the plan.

Then validate. The trainer looks for the files at their exact paths, so a file
in the wrong folder does not count.

## If something goes wrong

- **`mkdir` or `touch` says "No such file or directory".** A folder on the path
  does not exist yet. Use `mkdir -p` to create all parents first.
- **A file landed next to `plan.txt`.** You created it from the wrong folder.
  Run `pwd` to see where you are, then move it with `mv OLD NEW`, or create it
  again with the full path.
- **You are lost.** `cd ..` goes up one level; `ls` shows where you are.
- **A wrong file is in the way.** Reset; completed lessons are kept.
- **The text in `readme.txt` is wrong.** Run the `echo ... >` command again.

## How to know it worked

`ls -R projects` shows the same names as the plan, and `cat
projects/docs/readme.txt` prints `Start here.`.

## Going further

An empty extra folder does no harm. `man mkdir`, `man ls` and `man touch` give
the manuals where installed.
