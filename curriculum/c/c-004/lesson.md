# Static and dynamic linking

## What you will learn

- What the linker does with the C library, and the two ways to include it.
- What a **static** executable and a **dynamic** executable are, and how to build each.
- How to see what a program needs: `readelf -d`, `ldd`, `file`.
- Why musl is popular for static programs.

## Before you start

Finish "Functions, headers and separate files". You know compiling and linking are two steps and
that `printf` is not in your code; it is in the C library.

## Words you will meet

- **Static linking**: the linker copies the library code your program uses into the executable.
  The file is complete on its own.
- **Dynamic linking**: the executable holds only a note saying "I need libc". The code is loaded
  when the program starts.
- **Shared library**: a library file (`.so`, "shared object") that many programs load at once,
  so its code exists once in memory.
- **Dynamic loader** (also called the interpreter or `ld.so`): the program that runs first,
  finds the shared libraries, loads them and then starts your `main`.
- **ELF**: the file format of Linux executables and object files.
- **NEEDED**: an entry in an ELF file that names a shared library the program needs.
- **Archive**: a `.a` file, a bundle of object files. A static libc is `libc.a`.

## Background

When you link, there are two choices for the C library:

```text
 STATIC                                       DYNAMIC
 clang -static -o hello-static hello.c        clang -o hello-dyn hello.c

 +------------------------------+             +------------------------+
 | hello-static                 |             | hello-dyn              |
 |  your code (main)            |             |  your code (main)      |
 |  printf, puts, write ...     |             |  "needs libc.so"       |
 |  copied from libc.a          |             +-----------+------------+
 +------------------------------+                         |  at start-up
                                                          v
 one file, runs anywhere on the           +--------------------------------+
 same kind of CPU and kernel              | loader finds libc.so in memory |
                                          | shared by every program        |
                                          +--------------------------------+
```

| | Static | Dynamic |
| --- | --- | --- |
| File size | larger: the library code is inside | small |
| Needs libraries on the computer | no | yes, the right version |
| Starts | straight away | the loader runs first |
| Security fix in the library | rebuild every program | update one library file |
| Memory | each program carries its own copy | one shared copy |

**Why musl is liked for static programs.** A static program built with glibc is large
(hundreds of kilobytes for hello world) and has trouble with a few features such as looking up
users or hosts, because glibc loads extra libraries itself at run time. musl was designed to link
statically: the same hello world is about 140 KB, and nothing else is needed. That is why musl
suits small systems, containers and rescue tools. On FenrirOS even `libc.so` is the loader: the
dynamic loader and the C library are one file, `/lib/ld-musl-x86_64.so.1`.

## Walkthrough

**Step 1.** Build both. `hello.c` is the same program as before:

```console
$ clang -o hello-dyn hello.c
$ clang -static -o hello-static hello.c
```

**Step 2.** Run them. They behave the same:

```console
$ ./hello-dyn
linked!
$ ./hello-static
linked!
```

**Step 3.** Compare the sizes. `ls -l` shows the size in bytes in the fifth column. On a musl
system like FenrirOS the dynamic program is a few thousand bytes and the static one over a
hundred thousand. Another system or library gives other numbers; the order does not change:

```text
$ ls -l hello-dyn hello-static
-rwxr-xr-x 1 test test   5144 Dec 22 17:37 hello-dyn
-rwxr-xr-x 1 test test 145416 Dec 22 17:37 hello-static
```

**Step 4.** Ask the files what they are. `file` guesses from the contents:

```text
$ file hello-dyn hello-static
hello-dyn:    ELF 64-bit LSB pie executable, x86-64, dynamically linked,
              interpreter /lib/ld-musl-x86_64.so.1, not stripped
hello-static: ELF 64-bit LSB executable, x86-64, statically linked, not stripped
```

`interpreter` is the dynamic loader the kernel starts first.

**Step 5.** `readelf -d` prints the dynamic section, where the NEEDED entries live. Count the
lines that contain NEEDED with `awk`. (`n + 0` makes it print `0` when nothing matched. `grep -c`
also counts, but it ends with an error status when the count is zero, which stops scripts in
some shells.)

```console
$ readelf -d hello-dyn | awk '/NEEDED/ { n++ } END { print n + 0 }'
1
$ readelf -d hello-static | awk '/NEEDED/ { n++ } END { print n + 0 }'
0
```

A static program has no dynamic section at all, so there are no NEEDED lines. (`readelf` says
so, and the count is 0.) The one entry for `hello-dyn` is `libc.so`. On a glibc system it is
`libc.so.6`.

**Step 6.** `ldd` shows what the loader would load. It is a shell script around the loader, so
only run it on programs you trust:

```text
$ ldd hello-dyn
        /lib/ld-musl-x86_64.so.1 (0x7fc8ed2f9000)
        libc.so => /lib/ld-musl-x86_64.so.1 (0x7fc8ed2f9000)
$ ldd hello-static
/usr/lib/libc.so: hello-static: Not a valid dynamic program
```

The two lines for `hello-dyn` are the same file: musl's libc is its own loader. The error for
`hello-static` is the normal answer for a static program.

**Step 7.** Save your findings in the files the task asks for.

## Your task

1. Build `hello-dyn` (the usual way) and `hello-static` (with `-static`).
2. Save the number of NEEDED libraries of each in `needed-dyn.txt` and `needed-static.txt`.
3. Write `static` or `dynamic` in `bigger.txt`, whichever file is bigger.
4. Run `hello-dyn` and then `hello-static`, and save both outputs in `both.txt`.

## If something goes wrong

- **`cannot find -lc` or `libc.a: no such file`** when linking static: the static C library is
  not installed. On Debian and Ubuntu it comes with the libc development package; on musl
  systems it is in the musl development package.
- **`needed-static.txt` says 1.** The program is not static. Check that `-static` is in the
  command.
- **`bash: ./hello-dyn: No such file or directory`** while the file exists: the loader named in
  the file is missing. This happens when you copy a dynamic program to a computer with another
  C library. A static program has no such problem.
- **`both.txt` has only one line.** Use `>` for the first command and `>>` (append) for the second.

## How to know it worked

Both programs exist, the NEEDED counts are 1 and 0, `bigger.txt` says `static`, and `both.txt`
has two lines. Choose Validate my work in the lab menu.

## Further reference

- `man 1 readelf`, `man 1 ldd`, `man 1 file`; the musl FAQ on static linking
  (https://wiki.musl-libc.org/faq).
