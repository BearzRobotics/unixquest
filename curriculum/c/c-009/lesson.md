# extern, static and names between files

## What you will learn

- How one file uses a function or variable that another file defines: **`extern`** and
  declarations.
- What **`static`** does at file level: it makes a name private.
- The difference between **declaring** and **defining**.
- How the linker connects names, and how to list a file's exported names with `nm`.
- That a function can come from a different language: here, assembly.

## Before you start

Finish "Static and dynamic linking" and "Columns with awk". You know object files, `nm` and
`clang -c`.

**The assembly file in this lesson is for x86-64.** (`uname -m` must say `x86_64`.)

## Words you will meet

- **Declaration**: tells the compiler a name exists and its type, without creating it:
  `int add(int, int);` or `extern int total;`.
- **Definition**: creates the thing: the function body, or the variable with its storage.
- **`extern`**: "this variable is defined elsewhere". (Functions are `extern` by default.)
- **`static`** (at file level): the name is visible only inside this file.
- **Linkage**: whether a name can be used from other files. **External** linkage: yes.
  **Internal** linkage (`static`): no.
- **Symbol**: a name in an object file. `nm` lists them: `T` is code, `D` is data, lower-case
  letters (`t`, `d`) mean private, `U` means "undefined here, find it elsewhere".
- **Assembly file** (`.s`): machine instructions written as text. `clang` can assemble it.

## Background

Each `.c` file is compiled alone. The compiler sees only that one file, so when `main.c` calls
`bump()` it must be **told** what `bump` is; only the linker later finds the real one:

```text
   main.c                 util.c                 add.s
  +------------------+   +------------------+   +--------------+
  | extern int total;|   | int total = 0;   |   | add:  ...    |
  | void bump(void); |   | static int calls;|   +--------------+
  | int add(int,int);|   | static step()    |
  |                  |   | void bump() {..} |
  | main() { bump(); |   | void reset() {..}|
  |   total ...      |   +------------------+
  +--------+---------+            |                    |
           |   main.o has         |  util.o defines    |  add.o defines
           |   U bump U total     |  T bump T reset    |  T add
           |   U add              |  D total           |
           v                      v                    v
        +---------------------------------------------------+
        |  linker: match each U with a T or D -> program    |
        +---------------------------------------------------+
```

`static int calls;` and `static int step(void)` never leave `util.o`: they show as lower-case
`d` / `t` in `nm`, and other files cannot name them. That is how a file hides its details.

Two rules to remember:
1. A name may be **defined once** across the program, but **declared** in many files. Put
   shared declarations in a header (`.h`) and include it; then every file agrees.
2. `extern int total;` is only a declaration. `int total = 0;` (no `extern`) is the one
   definition.

## Walkthrough

**Step 1.** Read the three files. `util.c` defines `total`, `bump`, `reset`, plus private
`calls` and `step`. `add.s` is one function in assembly; `main.c` is unfinished.

**Step 2.** Try to build the unfinished program. The compiler does not know the names:

```text
$ clang -o prog main.c util.c add.s
main.c:...: error: call to undeclared function 'bump'; ISO C99 and later do not support implicit function declarations
main.c:...: error: use of undeclared identifier 'total'
```

**Step 3.** Add the declarations at the TODO in `main.c`:

```text
extern int total;
void bump(void);
int add(int, int);
```

**Step 4.** Build and run:

```text
$ clang -o prog main.c util.c add.s
$ ./prog
total=3
sum=5
```

`clang` assembled `add.s` by itself, compiled the two C files, and linked all three. Save the
output: `./prog > result.txt`.

**Step 5.** Look at the names in `util.o`:

```text
$ clang -c util.c
$ nm util.o
0000000000000000 T bump
0000000000000004 b calls
0000000000000040 T reset
0000000000000020 t step
0000000000000000 B total
```

(The numbers and the order differ between systems.) Upper-case letters are exported: `T` is
code and `B` is a variable that starts as zero (it lives in `.bss`; with a starting value
other than zero it would be `D`). Lower-case letters (`b`, `t`) are `static`, private to
this file. The exported names are `bump`, `reset` and `total`.

**Step 6.** Save a clean, sorted list of the exported names. `--defined-only -g` shows only
global names that exist here; the third column is the name:

```console
$ clang -c util.c
$ nm --defined-only -g util.o | awk '{ print $3 }' | sort
bump
reset
total
```

Send that to `exported.txt`.

## Your task

1. Add the three declarations to `main.c`.
2. Build `prog` from `main.c`, `util.c` and `add.s`, and save its output in `result.txt`.
3. Compile `util.c` to `util.o` and save the sorted exported names in `exported.txt`.

## If something goes wrong

- **`undefined reference to 'add'`** (or `undefined symbol: add`). `add.s` was not on the
  `clang` command line.
- **`error: use of undeclared identifier 'total'`.** The `extern int total;` line is missing.
- **`multiple definition of 'total'`.** You wrote `int total = 0;` in `main.c` too. Use
  `extern` there: it is a declaration, not a second definition.
- **`exported.txt` has `calls` or `step`.** You used plain `nm` without `-g`. Those are
  private (`static`).
- **`assembler messages` / unknown instruction.** The `.s` file is for x86-64 only.

## How to know it worked

`prog` exists, `result.txt` shows `total=3` and `sum=5`, and `exported.txt` has the three
names. Choose Validate my work in the lab menu.

## Further reference

- `man 1 nm`; the C standard on linkage; LLVM assembler documentation for the `.s` syntax.
