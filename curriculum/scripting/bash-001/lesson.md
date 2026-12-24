# Your first Bash script

## What you will learn

- What a Bash script is, and how to run it two ways: with `bash script.sh`, or as a
  program with `./script.sh`.
- What the first line, `#!/usr/bin/env bash`, is for.
- How to make a script executable with `chmod`.
- How to read what was typed after the script's name: `$1`, `$2` and `$@`.
- How to give a value a default, and why variables belong in double quotes.

## Before you start

Finish "Pipes and redirection". You should know how to write text into a file with
`>` and how `chmod` changes permissions. This lesson is about Bash. DKSH, this
project's own shell, is a different language with its own scripting lessons.

## Words you will meet

- **Script**: a text file of commands that a program reads and runs.
- **Interpreter**: the program that reads the script. Here it is `bash`.
- **Shebang**: the first line of a script when it starts with `#!`. It names the
  interpreter, as in `#!/usr/bin/env bash`.
- **Executable**: a file with the permission to be run as a program.
- **Positional parameter**: one of the words typed after the script's name. `$1` is
  the first, `$2` the second.
- **Default value**: what to use when a variable is empty or unset:
  `${1:-world}`.

## Background

Typing commands one at a time is useful. A script saves them so you can run them
again with a single command, and give them different inputs each time.

```text
greet.sh               a file with commands
  |
  |  bash greet.sh Ada          or      ./greet.sh Ada
  v                                         |
Bash reads it, with $1 = Ada                +-- the shebang line says "use bash"
  |
  v
Hello, Ada!
```

Screen-reader description: you give the file to Bash with its arguments, or you run the
file directly and the first line tells the system to use Bash. Either way Bash reads
the commands, with the first argument in `$1`, and prints the result.

Variables in Bash are made without `var`: `name=Ada` (no spaces around `=`). You get
the value back with a dollar sign: `$name`. **Always put the dollar in double quotes**
(`"$name"`): without quotes, a value with spaces is split into several words.

## Walkthrough

**Step 1.** Make a script. `cat > practice.sh <<'DONE'` means "put the lines that
follow into `practice.sh`, until a line that says only `DONE`". Type each line and
press Enter. While it waits, the shell starts each new line with `>`:

```text
cat > practice.sh <<'DONE'
#!/usr/bin/env bash
echo "Hello from a script"
DONE
```

```console
$ cat practice.sh
#!/usr/bin/env bash
echo "Hello from a script"
```

**Step 2.** Run it by giving the file to Bash. This works even when the file is not
executable:

```console
$ bash practice.sh
Hello from a script
```

**Step 3.** To run it as `./practice.sh` it needs the executable permission. Check the
permissions before and after:

```console
$ ls -l practice.sh | cut -c1-10
-rw-r--r--
$ chmod +x practice.sh
$ ls -l practice.sh | cut -c1-10
-rwxr-xr-x
$ ./practice.sh
Hello from a script
```

The `./` means "in this folder". Without it the shell looks for a program on its search
path and does not find yours.

**Step 4.** Arguments. `$1` is the first, `$#` counts them, and `"$@"` is all of them with
their spaces kept:

```text
cat > practice.sh <<'DONE'
#!/usr/bin/env bash
echo "count: $#, first: $1"
DONE
```

```console
$ ./practice.sh red green
count: 2, first: red
$ ./practice.sh 'red apple'
count: 1, first: red apple
```

**Step 5.** A default value. `${1:-world}` means "`$1`, or `world` when `$1` is empty or
missing":

```text
cat > practice.sh <<'DONE'
#!/usr/bin/env bash
name=${1:-nobody}
echo "I am $name"
DONE
```

```console
$ ./practice.sh
I am nobody
$ ./practice.sh Mia
I am Mia
```

**Step 6.** Always quote the variable. This script prints its first argument twice, once
without quotes and once with them:

```text
cat > practice.sh <<'DONE'
#!/usr/bin/env bash
printf "[%s]\n" $1
printf "[%s]\n" "$1"
DONE
```

```console
$ ./practice.sh 'two  words'
[two]
[words]
[two  words]
```

Without quotes Bash split the value into two words, and the double space was lost.

**Step 7.** Check a script without running it. `bash -n` prints nothing when the
syntax is fine and a message when it is not:

```console
$ bash -n practice.sh
```

## Your task

Write a script named `greet.sh` in the lab's top folder:

1. It starts with the line `#!/usr/bin/env bash`.
2. With a name as its argument it prints `Hello, NAME!`. For `Ada` it prints
   `Hello, Ada!`.
3. With no argument it prints `Hello, world!`.
4. A name with a space, such as `Grace Hopper`, is one argument when you quote it:
   `./greet.sh 'Grace Hopper'`. The script must print `Hello, Grace Hopper!`.
5. It is executable: permissions `rwxr-xr-x` (`chmod 755 greet.sh`, or `chmod +x`).

Try it yourself with `./greet.sh Ada` before you validate. The trainer checks the
permissions, checks the syntax, then runs the script three times and compares the
output exactly, including capital letters, punctuation and the final line break.

## If something goes wrong

- **"Permission denied".** The file is not executable yet: `chmod +x greet.sh`.
- **"No such file or directory" for `./greet.sh`.** You are in the wrong folder or the
  name is misspelled. Run `ls`.
- **"command not found" for `greet.sh`.** Add `./` in front: `./greet.sh`.
- **`Hello, !` with no name.** `$1` was empty. Use `${1:-world}`.
- **Only the first word of `Grace Hopper` is greeted.** The variable is missing double
  quotes, or the argument was not quoted when you ran the script.
- **A message about a line and "unexpected".** Run `bash -n greet.sh` and look at the
  line it names. Check every quote has a partner.
- **To start again,** `rm greet.sh`, or reset the lab; completed lessons are kept.

## How to know it worked

`./greet.sh Ada` prints `Hello, Ada!`, `./greet.sh` prints `Hello, world!`,
`ls -l greet.sh` starts with `-rwxr-xr-x`, and `bash -n greet.sh` prints nothing.

## Going further

`bash` reads two special files when you log in; `bash --norc --noprofile script.sh`
skips them, which is how the trainer runs your script so that its own settings
cannot change the result. The script's first line can name another interpreter, such as
`#!/bin/sh` for a simpler shell, but then Bash-only features may not work. DKSH
scripts live in their own track; `set -e` and the other safety options are covered in
the lessons on errors.
