# Shortcuts with symbolic links

## What you will learn

- What a symbolic link is, and how it differs from a copy.
- How to make one with `ln -s`, and how to read where it points.
- Why the order of the two names matters, and what a broken link looks like.

## Before you start

Finish "Tidy the inbox". You should know folders and paths such as
`releases/v2/app.txt`.

## Words you will meet

- **Symbolic link** (also **symlink** or **soft link**): a tiny special file whose
  only content is a path. Using it is like using that path.
- **Target**: the path stored in a link, the thing it points at.
- **Link name**: the name of the link itself.
- **Broken (dangling) link**: a link whose target does not exist.
- **Relative path**: a path that starts from the folder holding the link, not
  from the top of the filesystem.

## Background

A copy duplicates the data. A symbolic link duplicates nothing: it is a note
saying "the real thing is over there".

```text
latest  ->  releases/v2        (the link: just the text "releases/v2")
                |
                v
            releases/v2/app.txt  (the real file)
```

Screen-reader description: the name `latest` holds only the text
`releases/v2`; when a command opens `latest/app.txt` the system follows the text
and opens `releases/v2/app.txt`.

People use links so that a stable name such as `latest` can point to whichever
version is current. Change where the link points and everything that uses the
name follows.

## Walkthrough

Practise with a made-up shelf of boxes.

**Step 1.** Make two boxes, each with a file:

```console
$ mkdir -p shelf/box1 shelf/box2
$ echo apples > shelf/box1/fruit.txt
$ echo pears > shelf/box2/fruit.txt
```

**Step 2.** Make a link called `today` that points to `shelf/box1`. The target
comes first, the link name second:

```console
$ ln -s shelf/box1 today
$ cat today/fruit.txt
apples
```

**Step 3.** See the link itself. In `ls -l`, a link starts with `l`, and the
text after `->` is the target. The first ten characters show the kind:

```console
$ ls -l today | cut -c 1-10
lrwxrwxrwx
$ readlink today
shelf/box1
```

**Step 4.** Remove the link and point the name somewhere else. Removing a link
never touches the target:

```console
$ rm today
$ ln -s shelf/box2 today
$ cat today/fruit.txt
pears
$ cat shelf/box1/fruit.txt
apples
```

**Step 5.** A link can point at nothing. It is made without complaint, but using
it fails. The wording of the error differs between systems, so it is shown, not
run:

```text
$ ln -s shelf/missing broken
$ cat broken/fruit.txt
cat: broken/fruit.txt: No such file or directory
```

## Your task

The folder `releases` holds two versions of an application, and `docs` holds a
guide.

1. Make a symbolic link named `latest` that points to `releases/v2`.
2. Make a symbolic link named `guide` that points to `docs/guide.txt`.
3. Using the link, save the contents of `latest/app.txt` in `current-app.txt`.
   Do not name `releases` in that command.

Then validate. The trainer reads the text stored in each link and compares it
with the one the task asks for. It does not open the target through your link.

## If something goes wrong

- **The link ended up inside a folder.** If a folder with the link's name
  already exists, `ln -s` puts the new link inside it. Here `latest` does not
  exist yet, so use exactly `ln -s releases/v2 latest`.
- **You swapped the two names.** The target comes first. If you ran
  `ln -s latest releases/v2`, remove the wrong link with `rm`, then try again.
- **`ls -l latest` shows the wrong target.** Remove the link with `rm latest`
  (never `rm latest/`) and make it again.
- **`cat latest/app.txt` says "No such file".** The link is broken. Check the
  spelling of the target with `ls -R releases`.
- **The target is `/work/releases/v2` or something long.** Write the path
  relative to where the link lives: `releases/v2`.
- **You are lost.** Reset the lab; completed lessons are kept.

## How to know it worked

`readlink latest` prints `releases/v2`, `readlink guide` prints
`docs/guide.txt`, and `cat current-app.txt` prints `Application version 2`.

## Going further

A **hard link** (`ln` without `-s`) is a second name for the same data. It cannot
point to a folder and is not covered here. Links are everywhere in a real system:
`ls -l /usr/bin` shows many. A relative link is read from the folder that
contains the link, not from where you are standing when you use it. These
commands are programs, so they behave the same in Bash and DKSH. `man ln` and
`man readlink` give the manuals where installed.
