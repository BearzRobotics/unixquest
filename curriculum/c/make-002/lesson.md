# Make: variables, pattern rules and dependencies

## What you will learn

- How to stop repeating yourself in a Makefile: **variables** and **pattern rules**.
- The **automatic variables** `$@`, `$<` and `$^`.
- Why a rule must name the **header files** a source depends on, and what goes wrong without.
- How to use `make -n` to check your Makefile without building.

## Before you start

Finish "Make: build only what changed". You can read a Makefile with rules, targets,
prerequisites and recipes.

## Words you will meet

- **Variable**: `CC = clang`, used as `$(CC)`.
- **`CFLAGS`**: by convention, the options passed to the C compiler. **`OBJS`**: by
  convention, the list of object files.
- **Pattern rule**: a rule with `%` that matches many files: `%.o: %.c` means "any `.o` file is
  built from the `.c` file with the same name".
- **Automatic variables**: filled in by `make` for each rule:
  - `$@` the target of the rule,
  - `$<` the first prerequisite,
  - `$^` all the prerequisites.
- **Header dependency**: telling `make` that an object file also depends on the headers its
  source includes.
- **Dry run**: `make -n` prints the commands without running them.

## Background

The Makefile you inherited has one rule per object file. Each looks almost the same. With ten
sources you would have ten near copies. Pattern rules say it once:

```text
   old (repeated for every file)           new (once, for all)
   ----------------------------           ---------------------------------------
   main.o: main.c calc.h                  %.o: %.c
   <TAB>clang -c main.c                   <TAB>$(CC) $(CFLAGS) -c -o $@ $<
   calc.o: calc.c calc.h
   <TAB>clang -c calc.c                   For main.o:  $@ = main.o   $< = main.c
```

The rule `%.o: %.c` knows only about `.c` files. It does not know that `main.c` includes
`calc.h`. If `calc.h` changes and `make` does not know, nothing is rebuilt and your program
mixes old and new code (a very confusing bug). So add the dependency separately:

```text
   $(OBJS): calc.h          every object file also depends on calc.h
```

Rules with no recipe just add prerequisites. `make` combines them with the pattern rule.

```text
   calc.h --+--> main.o (from main.c) --+
            |                           +--> calc   (linked with $^ = main.o calc.o)
   calc.h --+--> calc.o (from calc.c) --+
```

## Walkthrough

**Step 1.** Look at the current Makefile with `cat Makefile`. It is the one from the last
lesson. Build it and watch how it behaves when a header changes:

```console
$ make
clang -c main.c
clang -c calc.c
clang -o calc main.o calc.o
$ touch calc.h
$ make -n
clang -c main.c
clang -c calc.c
clang -o calc main.o calc.o
```

It already knows about `calc.h`, but it repeats itself and has no warning flags.

**Step 2.** Rewrite the Makefile. Open it in an editor (`edit Makefile`) and replace everything
with the version below. **The recipe lines start with a tab character.** (If your editor
inserts spaces, you will see `missing separator`.)

```text
CC = clang
CFLAGS = -Wall -Wextra
OBJS = main.o calc.o

calc: $(OBJS)
	$(CC) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(OBJS): calc.h

run: calc
	./calc

clean:
	rm -f calc $(OBJS)

.PHONY: run clean
```

Line by line: `calc` is the first rule, so it is the default. `$@` is `calc` and `$^` is
`main.o calc.o`. The pattern rule builds any `.o`. `$(OBJS): calc.h` adds the header. `.PHONY`
lists the targets that are tasks and not files.

**Step 3.** Build from scratch (`make clean` first), then check that a change to **one**
source rebuilds only that file. `make -n` shows what would run:

```text
$ make clean
$ make
clang -Wall -Wextra -c -o main.o main.c
clang -Wall -Wextra -c -o calc.o calc.c
clang -o calc main.o calc.o
$ touch calc.c
$ make -n
clang -Wall -Wextra -c -o calc.o calc.c
clang -o calc main.o calc.o
```

Only `calc.o` is rebuilt, then the link. Save that plan: `make -n > plan-c.txt`.

**Step 4.** Now rebuild and change the **header**. Both files include it, so both must be
compiled again. That is the point of `$(OBJS): calc.h`:

```text
$ make
$ touch calc.h
$ make -n
clang -Wall -Wextra -c -o main.o main.c
clang -Wall -Wextra -c -o calc.o calc.c
clang -o calc main.o calc.o
```

Save it: `make -n > plan-h.txt`.

**Step 5.** Last, use the `run` target, quietly: `make -s run > result.txt` (it builds first if
needed).

## Your task

1. Replace the Makefile with the version above.
2. Run `make` (to build everything). `touch calc.c`; `make -n > plan-c.txt`.
3. Run `make`, then `touch calc.h`; `make -n > plan-h.txt`.
4. `make -s run > result.txt`

## If something goes wrong

- **`Makefile:N: *** missing separator. Stop.`** A recipe line starts with spaces, not a tab.
- **`plan-c.txt` shows `clang -c calc.c`.** You are still running the old Makefile; the new
  recipe has `$(CFLAGS)`, `-o $@` and `$<`.
- **`plan-h.txt` lists only the link line, or is empty.** `$(OBJS): calc.h` is missing, or you did
  not run `make` before touching `calc.h`.
- **`plan-c.txt` lists both files.** You touched the header, or you did not build first.
- **`make: Nothing to be done for 'calc'.`** Right when nothing changed. `touch` something first.

## How to know it worked

`plan-c.txt`, `plan-h.txt` and `result.txt` hold the right text. Choose Validate my work in
the lab menu.

## Further reference

- `man 1 make`; the GNU Make manual, "Pattern Rules" and "Automatic Variables"
  (https://www.gnu.org/software/make/manual/).
- Real projects generate header dependencies automatically (`clang -MMD`). That is a next step.
