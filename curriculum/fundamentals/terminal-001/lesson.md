# Meet the terminal

## What you will learn

- How to see which files are in a folder, with `ls`.
- How to read a file on the screen, with `cat`.
- How to read carefully, find one piece of information, and act on it.

## Before you start

Finish "Your first command" first. You should know what a prompt is, how to
press Enter to run a command, and what `echo word > file` does.

## Words you will meet

- **Folder** (also called a **directory**): a place that holds files and other
  folders.
- **Working directory**: the folder the shell is "standing in" right now. A
  bare file name such as `welcome.txt` means "that file in the working
  directory".
- **Option**: a small extra word that starts with `-` and changes how a command
  behaves, such as `-1` in `ls -1`.
- **Append**: to add to the end of a file instead of replacing it. The symbol
  `>>` appends.

## Background

You can think of the shell as a person standing in one room of a large house,
the working directory. The commands `ls` and `cat` are like looking around the
room (`ls`) and reading a note you find there (`cat`).

```text
  working directory (the room you are in)
  +-------------------------------+
  |  welcome.txt     <- a file    |
  +-------------------------------+
     ls      -> tells you what is in the room
     cat X   -> prints what is written in file X
```

Screen-reader description: `ls` lists names; `cat` followed by a name prints
that file's text.

On your screen, plain `ls` may print the names side by side to save space. The
option `-1` (the digit one) asks for one name per line, which is easier to read
and is what this lesson shows.

## Walkthrough

You will practise with files you make yourself. Your real task uses a different
file.

**Step 1.** Make a file with two lines. `>` starts or replaces a file, and `>>`
adds a line at the end:

```console
$ echo apple > fruits.txt
$ echo banana >> fruits.txt
```

Neither command prints anything. They only change the file.

**Step 2.** Look at what is in the working directory. Your lab already holds one
file, so you will see two names:

```console
$ ls -1
fruits.txt
welcome.txt
```

**Step 3.** Read a file with `cat`:

```console
$ cat fruits.txt
apple
banana
```

If you ever make a mistake with `>`, remember that it replaces the file. Run
the command again to repair it.

## Your task

1. Use `ls -1` to see the files in your lab.
2. Use `cat` to read `welcome.txt`. Read it slowly. Somewhere inside is a line
   that starts with `Secret word:`.
3. Create a file named `reply.txt` that contains **only** the secret word, on a
   line of its own. Do not copy the words `Secret word:`.
4. Check your work with `cat reply.txt`.

Then ask the trainer to validate. It compares the whole file, so spelling and
the line ending matter.

## If something goes wrong

- **`cat` says there is no such file.** Check the spelling, and run `ls -1` to
  confirm the file is in your working directory. Capital letters matter.
- **`reply.txt` contains extra words.** Run the `echo` command again with only
  the secret word. `>` replaces the file.
- **The word appears twice.** You probably used `>>` twice. Use a single `>` to
  start over.
- **The text scrolled past too fast.** Run `cat welcome.txt` again; nothing is
  lost. Scroll up with your terminal's scrollbar or Shift+PageUp.
- **You want to start over.** Use the trainer's reset; completed lessons stay.

## How to know it worked

`cat reply.txt` prints one short line that contains the secret word and nothing
else. Validation reports both objectives as passed.

## Going further

The same commands work in Bash and DKSH. `man ls` and `man cat` show the
manuals where they are installed; the practice area may not include them.
