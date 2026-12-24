# Your first DKSH script

## What you will learn

- What a script is and how to run one with `dksh`.
- How to print text, keep a value in a variable, and read what was typed after the
  script's name.
- How to make a choice with `if`, and how to check a script before running it.

## Before you start

Finish "Pipes and redirection". You should know how to write text into a file with
`>`. This lesson uses DKSH, the shell and scripting language of this project. It is
a different language from Bash: Bash scripts have their own lessons.

## Words you will meet

- **Script**: a text file of instructions that a program reads and carries out.
- **Interpreter**: the program that reads the script. Here it is `dksh`.
- **Argument**: a word typed after the script's name, such as `Ada` in
  `dksh greet.dksh Ada`.
- **Variable**: a name that holds a value, made with `var`.
- **String**: text in quotes. Inside double quotes, `${name}` is replaced by the
  value of the variable `name`.
- **Syntax**: the grammar of a language. A syntax error means the interpreter cannot
  understand the line.

## Background

Typing commands one at a time is useful. A script saves them so that you can run
them again with one command, and give them different inputs each time.

```text
greet.dksh        a file with instructions
   |
   v   dksh greet.dksh Ada
the interpreter reads it, with the list args = ["Ada"]
   |
   v
Hello, Ada!       what it prints
```

Screen-reader description: you run `dksh` and give it the script's name and any
arguments; it reads the file, makes the arguments available in a list called
`args`, and prints whatever the script says to print.

## Walkthrough

Practise with a script called `practice.dksh`; the task uses `greet.dksh`.

**Step 1.** Make a one-line script. The single quotes keep the shell from changing
the text before it reaches the file. The `\n` inside is DKSH's line break:

```console
$ echo 'print("Hello from a script\n")' > practice.dksh
$ cat practice.dksh
print("Hello from a script\n")
```

**Step 2.** Run it with `dksh`:

```console
$ dksh practice.dksh
Hello from a script
```

**Step 3.** Use a variable. `var` makes one, and `${...}` inside double quotes
inserts it. A script usually has one statement on each line. `cat > FILE <<< 'TEXT'`
puts `TEXT` into `FILE`, and the quoted text may cover several lines: press Enter
and keep typing until you close the quote:

```text
cat > practice.dksh <<< 'var animal = "otter"
print("I like the ${animal}\n")'
```

```console
$ dksh practice.dksh
I like the otter
```

**Step 4.** Read arguments. `args` is a list, counting from 0, and `len(args)` is how
many arguments there are:

```console
$ echo 'print("count: ${len(args)}, first: ${args[0]}\n")' > practice.dksh
$ dksh practice.dksh red green
count: 2, first: red
```

**Step 5.** Choose with `if`. The part in braces runs only when the condition is
true:

```text
cat > practice.dksh <<< 'var n = "nobody"
if (len(args) > 0) {
  n = args[0]
}
print("${n}\n")'
```

```console
$ dksh practice.dksh
nobody
$ dksh practice.dksh Mia
Mia
```

**Step 6.** Check syntax without running anything. No output means no problem:

```console
$ dksh -n practice.dksh
```

A mistake is reported with a line number. The exact wording belongs to the
interpreter, so this sample is shown and not run:

```text
$ echo 'print("oops"' > broken.dksh
$ dksh -n broken.dksh
error: ...
```

## Your task

Write a script named `greet.dksh` in the lab's top folder:

1. With a name as its argument it prints `Hello, NAME!` and a line break. For
   `Ada` it prints `Hello, Ada!`.
2. With no argument it prints `Hello, world!`.
3. A name with a space, such as `Grace Hopper`, is one argument when you quote it:
   `dksh greet.dksh 'Grace Hopper'`. The script must print
   `Hello, Grace Hopper!`.

Try it yourself with `dksh greet.dksh Ada` before you validate. The trainer checks
the syntax, then runs the script three times and compares the output exactly,
including capital letters, punctuation and the final line break.

## If something goes wrong

- **"No such file".** You are in the wrong folder, or the name is misspelled. Run
  `ls` and look for `greet.dksh`.
- **An error mentioning the line and column.** Run `dksh -n greet.dksh`. Check that
  every `(` has a `)` and every `{` has a `}`.
- **The output has `${name}` in it.** The text was inside single quotes in your
  script. In the script file, use double quotes around the text.
- **The output has no line break, or the next prompt appears on the same line.**
  End the text with `\n`.
- **It prints `Hello, !` with no name.** `name` was set to something empty. Start with
  `var name = "world"`.
- **The script stops with "index 0 out of range".** It asked for `args[0]` when no
  argument was given. Check `len(args) > 0` first.
- **Not sure what the file holds.** `cat greet.dksh` shows it. To start again, remove
  it with `rm greet.dksh` or reset the lab; completed lessons are kept.

## How to know it worked

`dksh greet.dksh Ada` prints `Hello, Ada!`, `dksh greet.dksh` prints
`Hello, world!`, and `dksh -n greet.dksh` prints nothing.

## Going further

DKSH stops a script when a command in it fails. Bash keeps going unless a script
asks it to stop with `set -e`; the Bash lessons cover that option.
That is one reason Bash and DKSH have separate lessons: the same idea can be written
differently. `dksh --help` lists the options. Nothing in this lesson needs the
network.
