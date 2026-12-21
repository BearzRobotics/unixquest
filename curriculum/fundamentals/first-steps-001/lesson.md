# Your first command

## What you will learn

- What the terminal, the shell and the prompt are.
- How to type a command, run it, and read what comes back.
- How to save what a command prints into a file.

You need no experience. If you can type, you can do this lesson. Take your
time: nothing here is timed, and you cannot break your own computer, because
everything you type runs inside a disposable practice area called the **lab**.

## Words you will meet

- **Terminal**: a window where you type instructions as text instead of
  clicking with a mouse.
- **Shell**: the program inside the terminal that reads your instructions and
  carries them out. Bash and DKSH are two different shells.
- **Prompt**: the short piece of text the shell shows when it is waiting for
  you, often ending in `$`. It means "I am ready; type something".
- **Command**: one instruction, such as `echo`. A command is a program the shell
  starts for you.
- **Argument**: extra information you give a command, written after its name.
- **File**: a named container for information, like a document on your computer.
- **Output**: whatever a command prints back to you.

## Background

When you use a phone or a normal computer, you click icons. The terminal is a
different way to do the same jobs: you type a short instruction and press the
**Enter** key. Enter means "go". Nothing runs until you press it.

```text
 you type          the shell runs it         you see
 -----------       ------------------        ------------------
 echo hello   -->  the program "echo"   -->  hello
```

Screen-reader description: you type a line, press Enter, and the result appears
on the next line.

Here is how this lesson shows a session. A line that starts with `$ ` is what
**you** type; the `$ ` itself is the prompt, so do **not** type it. Lines
without `$ ` are what the computer prints back. Your own prompt may look a
little different (it may show a name or a folder before the `$`). That is
normal.

## Walkthrough

You will practise on a file called `practice.txt`. Your real task, later, uses a
different file, so you can experiment freely.

**Step 1.** `echo` prints whatever words you give it. Type `echo hello` and
press Enter:

```console
$ echo hello
hello
```

`echo` is the command and `hello` is its argument. The computer printed
`hello` and then showed a new prompt, ready for your next instruction.

**Step 2.** You can give more than one word:

```console
$ echo hello world
hello world
```

**Step 3.** The symbol `>` means "put the output into a file instead of
showing it on the screen". It is called a **redirection**. If the file does not
exist, it is created. If it does exist, its old contents are replaced.

```console
$ echo Practice > practice.txt
```

Nothing is printed: the output went into the file. No news is good news here.

**Step 4.** Use `cat` ("concatenate", but think "show me this file") to print
a file:

```console
$ cat practice.txt
Practice
```

**Step 5.** Use `ls` ("list") to see which files are in your current folder:

```console
$ ls
practice.txt
```

That is all the tools you need. Notice what happened: you made a file with one
command and read it back with another.

## Typing tips

- **Capital letters matter.** `echo` works; `Echo` does not. Unix treats upper
  and lower case as different.
- **Spaces matter.** `echo hello` has a space between the command and its
  argument. `echohello` is a different (unknown) command.
- **Backspace** fixes a typo before you press Enter.
- **Up arrow** brings back the previous command so you can run or edit it.
- **Ctrl-C** (hold Ctrl, press C) cancels a command that is stuck or that you
  started by mistake. Nothing is lost. *In unixquest's practice lab, in this
  early version, Ctrl-C also closes the lab shell and takes you back to the
  menu. Your files are kept: choose "Open a shell" to go back in.*
- **Tab** finishes a long name for you: type the first letters of a file name
  and press Tab.

## Your task

Create a file named `first.txt` that contains the words `My first command` and
nothing else, on a line of its own.

1. Use `echo` with those three words.
2. Use `>` to put the output into `first.txt`.
3. Use `cat first.txt` to check what you made. It should show exactly
   `My first command`.

When you are happy with it, ask the trainer to **validate**. The trainer looks
at the file you made, not at the commands you typed, so any correct way works.

## If something goes wrong

- **The shell says the command was not found.** Check the spelling and the
  capital letters. For example, `Echo` or `ehco` is not `echo`. The message
  wording differs between shells, but it always names what you typed.
- **Nothing seems to happen after you press Enter.** If you see a new prompt,
  the command ran and printed nothing. If you see no prompt, the command may be
  waiting: press Ctrl-C. (In the practice lab that returns you to the
  unixquest menu with your files kept; open the shell again to carry on.)
- **The file has the wrong words.** Run the `echo ... > first.txt` command
  again. `>` replaces the old contents, so you can repeat as often as you like.
- **You are not sure what you typed.** Press the Up arrow to see your previous
  command.
- **You want to start over.** Use the trainer's reset. Your finished lessons are
  kept.

## How to know it worked

`cat first.txt` prints one line, `My first command`. Validation then reports
success. If it reports a mismatch, compare your `cat` output with the words in
the task, letter by letter.

## Going further

`man echo` shows the manual page for `echo` where manual pages are installed.
The practice area may not include them. Both Bash and DKSH behave the same for
everything in this lesson.
