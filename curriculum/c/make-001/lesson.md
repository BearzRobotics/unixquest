# Make: build only what changed

## What you will learn

- What `make` does and why large projects use it.
- How to read a **Makefile**: targets, prerequisites and recipes.
- How `make` decides what to rebuild, from the **timestamps** of files.
- How to use variables, `clean` and `run` targets, and `make -n` to see a plan.

## Before you start

Finish "Functions, headers and separate files". You can compile files to `.o` and link them.
That is exactly what `make` automates.

## Words you will meet

- **Make**: a program that runs commands to build files, but only the ones that are out of date.
- **Makefile**: the file `make` reads. It describes how to build things.
- **Target**: a thing to build, written before the colon: `calc: main.o calc.o`.
- **Prerequisite** (or dependency): a file the target is built from, written after the colon.
- **Recipe**: the commands that build the target. Each recipe line **starts with a tab
  character**, not spaces.
- **Rule**: a target, its prerequisites and its recipe together.
- **Timestamp**: the time a file was last changed. `make` rebuilds a target when a
  prerequisite is newer than it.
- **Variable**: a name for text, set with `CC = clang` and used as `$(CC)`.
- **Phony target**: a name that is a task, not a file, such as `clean`. Listed after
  `.PHONY:`.

## Background

Compiling by hand is fine for three files. For three hundred you want the computer to
remember which ones changed. A rule says "to make this, you need that, and here is how":

```text
 target       prerequisites
   |              |
 calc:  main.o  calc.o            <- what calc is built from
 <TAB>  $(CC) -o calc main.o calc.o   <- recipe: how to build it
```

`make` reads all rules and draws a graph of what depends on what:

```text
 main.c ---+
 calc.h ---+--> main.o ---+
                          +--> calc  ---> run
 calc.c ---+              |
 calc.h ---+--> calc.o ---+
```

When you type `make`, it works backwards from the first target (`calc`). For each file it asks:
"does this exist, and is it newer than everything it depends on?" If not, it runs the recipe.
Touch only `calc.c` and only `calc.o` and `calc` are rebuilt: `main.o` is still current. That
saves minutes on a big project.

The first target in the file is the default. `make clean` and `make run` name other targets.
This lesson uses GNU Make (version 4); the same Makefile works with it on any Linux.

## Walkthrough

**Step 1.** Read the Makefile with `cat Makefile`. Three rules build the program, `run`
starts it, `clean` deletes what was built. `$(CC)` is replaced by `clang`.

**Step 2.** Build:

```console
$ make
clang -c main.c
clang -c calc.c
clang -o calc main.o calc.o
```

`make` prints each command before running it. The order follows the graph: the objects first,
then the link.

**Step 3.** Run `make` again. Nothing changed, so nothing is rebuilt:

```console
$ make
make: 'calc' is up to date.
```

Save that message for the task: `make > noop.txt`.

**Step 4.** Pretend you changed `calc.c`. `touch` sets a file's time to now. `make -n` ("dry
run") prints what it **would** do, and runs nothing:

```console
$ touch calc.c
$ make -n
clang -c calc.c
clang -o calc main.o calc.o
```

Only `calc.o` and the link need to run; `main.c` was not touched. Save the plan:
`make -n > plan.txt`. (The real build would also be right now; do not run it before saving
the plan, or `make -n` has nothing to show.)

**Step 5.** Build again if you like, and use the `run` target. `-s` is "silent": it stops
`make` printing the recipe lines, so only the program's output remains:

```console
$ make -s run
5
12
```

Save it: `make -s run > result.txt`.

**Step 6.** Clean up. The `clean` target removes the built files:

```console
$ make clean
rm -f calc main.o calc.o
```

Look at what is left with `ls`: the sources, the Makefile and the text files you saved are
there; `calc`, `main.o` and `calc.o` are not.

`rm -f` does not complain if a file is missing.

## Your task

1. Build with `make`, run `make` again and save its message in `noop.txt`.
2. `touch calc.c`, then save the output of `make -n` in `plan.txt`.
3. Save the output of `make -s run` in `result.txt`.
4. Finish with `make clean`.

## If something goes wrong

- **`Makefile:4: *** missing separator. Stop.`** A recipe line starts with spaces instead of a
  tab. Retype the line starting with a tab. A tab and eight spaces look alike.
- **`make: *** No rule to make target 'x'.`** The file or target `x` does not exist or is
  misspelled.
- **`make: Nothing to be done for 'all'.`** A different message with the same meaning: it is
  already built.
- **`plan.txt` is empty or says the file is up to date.** You did not touch `calc.c` before
  `make -n`, or you already built after touching it.
- **`noop.txt` shows the compile commands.** It was the first `make`. Run `make` once more.

## How to know it worked

`noop.txt`, `plan.txt` and `result.txt` hold the right text, and `calc`, `main.o` and `calc.o`
are gone. Choose Validate my work in the lab menu.

## Further reference

- `man 1 make`; the GNU Make manual (https://www.gnu.org/software/make/manual/).
