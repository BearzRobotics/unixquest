# Functions, headers and separate files

## What you will learn

- How to write and call a **function**, and what a **declaration** is.
- Why programs are split into `.c` files and **headers** (`.h`), and what `#include "..."` does.
- That building a program has two steps: **compiling** each file, then **linking** them.
- How to read the symbols in an object file with `nm`.

## Before you start

Finish "Values, types and loops". You should know `int`, `printf` and how to compile one file.

## Words you will meet

- **Function**: named code that takes values in (**parameters**) and gives one back (the
  **return value**). `int add(int a, int b)` takes two ints and returns an int.
- **Declaration**: a line that tells the compiler a function exists and what its inputs and
  output are, without giving the code: `int add(int a, int b);`
- **Definition**: the function with its body, the code that does the work.
- **Header**: a `.h` file that holds declarations. Other files `#include` it.
- **Include guard**: the `#ifndef`, `#define`, `#endif` lines that stop a header being pasted
  in twice.
- **Object file**: the result of compiling one `.c` file, with `-c`. It is machine code, not yet
  a program. It ends in `.o`.
- **Linker**: the tool that joins object files and libraries into one program.
- **Symbol**: a name in an object file, such as a function.
- **Undefined symbol**: a name an object file uses but does not contain. The linker must find it
  somewhere else.

## Background

Real programs are too big for one file. C splits them so each file can be compiled alone:

```text
   calc.h             (declarations: what exists)
     |  #include          |  #include
     v                    v
   calc.c              main.c
 (definitions)     (uses add and triple)
     |                    |
   clang -c             clang -c
     v                    v
   calc.o              main.o            printf lives in the
     \                  /                C library (musl)
      \                /                      |
       +---- clang (link) ---- + ------------+
                  |
                  v
                calc  (the program)
```

`main.c` calls `add`, but it only sees the **declaration** in `calc.h`. That is enough for the
compiler to check the call. The code for `add` is in `calc.o`. Matching the name `add` in
`main.o` to the code in `calc.o` is the **linker's** job.

A header is included with quotes for your own files (`"calc.h"`) and angle brackets for system
headers (`<stdio.h>`). The include guard stops two includes of the same header from declaring
everything twice, which is an error for some declarations.

## Walkthrough

**Step 1.** Read the three files with `cat calc.h calc.c main.c`.

**Step 2.** Compile each `.c` file on its own. `-c` means "compile only, do not link":

```console
$ clang -c calc.c
$ clang -c main.c
$ ls *.o
calc.o
main.o
```

**Step 3.** Look inside the object files with `nm`. It lists symbols. `T` means "defined in the
code (text) section here", `U` means "undefined: used but defined elsewhere". The addresses are
all zero because nothing is placed yet. This output is from the musl system FenrirOS; another
library or compiler may order or number things differently:

```text
$ nm calc.o
0000000000000000 T add
0000000000000010 T triple

$ nm main.o
                 U add
0000000000000000 T main
                 U printf
                 U triple
```

`main.o` defines `main` and needs `add`, `printf` and `triple`. The first two come from
`calc.o` and the C library. **If you try to link `main.o` alone, it fails** with `undefined
reference to add`.

**Step 4.** Link the two objects. `clang` sees `.o` files and calls the linker, which also adds
the C library:

```console
$ clang -o calc main.o calc.o
$ ./calc
5
12
```

Save it: `./calc > result.txt`.

**Step 5.** Collect the symbol lists with `nm` options that print only what you want. `--defined-only`
keeps the symbols that are defined, `-u` (or `--undefined-only`) the ones that are not, `-g` the
global ones, and `awk '{print $NF}'` keeps the last column, the name:

```console
$ nm -g --defined-only calc.o | awk '{print $NF}' | sort > defined.txt
$ nm -u main.o | awk '{print $NF}' | sort > needed.txt
$ cat defined.txt needed.txt
add
triple
add
printf
triple
```

(`awk` is the text tool from the text lessons.)

## Your task

1. Compile `calc.c` and `main.c` separately into `calc.o` and `main.o`.
2. Link them into a program called `calc`, run it, and save the output in `result.txt`.
3. Save the symbols `calc.o` defines in `defined.txt` and the ones `main.o` needs in `needed.txt`.

## If something goes wrong

- **`undefined reference to 'add'`** while linking: you left `calc.o` out of the link command.
- **`fatal error: 'calc.h' file not found`**: you are in the wrong folder, or the file name is
  mistyped. The quotes make the compiler look next to the `.c` file first.
- **`conflicting types for 'add'`**: the header and the definition disagree. Fix one of them.
- **`needed.txt` has an extra name.** Some tools add a suffix such as `@GLIBC_2.2.5` or
  `@plt` to names. On a musl system names have no suffix. If you see one, cut it off with
  `sed 's/@.*//'`.

## How to know it worked

The two object files and `calc` exist, `result.txt` holds `5` and `12`, and the two symbol
lists are right. Choose Validate my work in the lab menu.

## Further reference

- `man 1 nm`, `man 1 clang`.
