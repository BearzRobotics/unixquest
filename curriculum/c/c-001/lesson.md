# Your first C program

## What you will learn

- What a compiler is, and what **source code** and a **program** are.
- How to compile a C file with `clang` and run the result.
- What every line of the smallest useful C program means.
- What **musl** is, and why these lessons use it.
- How to change the source, build again, and see the change.

## Before you start

Finish "Pipes and redirection". You need `cat`, `ls`, `>` and the idea that a file is text
stored under a name. You do not need to know any programming.

## Words you will meet

- **Source code**: the text a person writes, in a programming language. A C file ends in `.c`.
- **Compiler**: a program that reads source code and writes a program the computer can run
  directly. The compiler on FenrirOS is `clang`.
- **Executable** (also called a program or a binary): a file the computer can run. The compiler
  makes it; it is not text.
- **Compile**: to turn source code into an executable.
- **Library**: ready-made code that your program borrows, such as the code that prints text.
- **C library** (libc): the library every C program uses. It holds `printf` and hundreds of
  other basic functions. FenrirOS uses the **musl** C library.
- **Function**: a named piece of code you can run, such as `printf` or `main`.
- **Header**: a file of promises about a library, such as `stdio.h`. `#include` pastes it in.
- **Exit status**: the number a program leaves behind when it ends. 0 means it went well.

## Background

A computer cannot run text like `printf("Hello")` directly. A compiler translates it first:

```text
   hello.c            clang              hello
 +-----------+    +-----------+    +---------------+
 | source    | -> |  compiler | -> | executable    |
 | (text)    |    | + libc    |    | (machine code)|
 +-----------+    +-----------+    +---------------+
```

C is old, small and everywhere: operating systems, shells, `ls` and `clang` itself are written
in it. Learning it shows you what the other tools are made of.

**Why musl?** The C library decides what `printf`, `malloc` and the rest do. Most Linux
distributions use glibc, a large library with many extras. FenrirOS uses **musl**, a small
library that follows the C and POSIX standards closely and leaves out the extras. That makes it
strict: code that compiles and runs on musl is written to the standard, so it almost always
works everywhere else too. These lessons are written for musl. Where a command prints
something that differs between libraries, the lesson says so.

## Walkthrough

You will work in the practice lab. The file `hello.c` is already there.

**Step 1.** Read the program:

```console
$ cat hello.c
#include <stdio.h>

int main(void)
{
    printf("Hello, world!\n");
    return 0;
}
```

What each line does:

- `#include <stdio.h>` pastes in the header that promises `printf`. Without it the compiler
  does not know what `printf` is.
- `int main(void)` starts the function named `main`. Every C program begins running at
  `main`. `int` says it hands back a whole number when it finishes. `void` says it takes no
  input.
- The braces `{` and `}` hold the body of the function.
- `printf("Hello, world!\n");` prints the text. `\n` means "start a new line". Every statement
  ends with a semicolon.
- `return 0;` ends `main` with exit status 0, which means success.

**Step 2.** Compile it. `-o hello` names the result `hello`:

```console
$ clang -o hello hello.c
```

Nothing is printed when it works. If you see lines starting with `hello.c:`, they are errors:
they name the file, the line number and what is wrong. Fix the file and compile again.

**Step 3.** Run it. The `./` means "the program in this folder":

```console
$ ./hello
Hello, world!
```

Save what it prints in a file with the redirection you already know:

```console
$ ./hello > first.txt
$ cat first.txt
Hello, world!
```

**Step 4.** Change the source. `sed` replaces text in a file; `-i` changes the file itself:

```console
$ sed -i 's/world/musl/' hello.c
$ cat hello.c
#include <stdio.h>

int main(void)
{
    printf("Hello, musl!\n");
    return 0;
}
```

**Step 5.** The program on disk is still the old one. A change to the source does nothing until
you compile again:

```console
$ ./hello
Hello, world!
$ clang -o hello hello.c
$ ./hello
Hello, musl!
$ ./hello > second.txt
```

## Your task

1. Compile `hello.c` into a program called `hello`.
2. Run it and save what it prints in `first.txt`.
3. Change `world` to `musl` in `hello.c`.
4. Compile again, run it, and save what it prints in `second.txt`.

## If something goes wrong

- **`clang: command not found`.** This computer has no `clang`. The lesson tells you what to
  install; your lab cannot run without it.
- **`error: ... use of undeclared identifier 'printf'`.** The `#include <stdio.h>` line is
  missing or mistyped.
- **`./hello: No such file or directory`.** The compile failed, or you are in another folder.
  Run `ls` to see what is here.
- **The program still says `world`.** You changed the source but did not compile again.
- **`hello.c` has a strange shape after `sed`.** Start again with the Reset choice in the lab
  menu; the file goes back to the start.

## How to know it worked

`hello` is an executable file, `first.txt` holds `Hello, world!`, `hello.c` says `musl`, and
`second.txt` holds `Hello, musl!`. Choose Validate my work in the lab menu.

## Further reference

- `man 1 clang`, `man 3 printf`.
- The C standard describes `main` and `printf`; musl follows it closely (https://musl.libc.org).
