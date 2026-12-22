# Map files: what the linker did

## What you will learn

- What a **map file** is and how to ask the linker for one.
- How to read it: where each piece of your program and of the C library ended up.
- What **sections** are (`.text`, `.data`, `.bss`, `.rodata`) and what `size` reports.
- How to see which library code a static program really contains.

## Before you start

Finish "Static and dynamic linking". You know the linker joins object files and libraries.

## Words you will meet

- **Map file**: a text report the linker writes, listing every piece it placed and where.
- **Section**: a named block in an object file or program. The linker puts all sections of the
  same name together.
- **`.text`**: the section for machine code (the instructions).
- **`.rodata`**: read-only data, such as the text in `"linked!"`.
- **`.data`**: variables that start with a value, such as `int x = 5;` at the top of a file.
- **`.bss`**: variables that start as zero. The file does not store them, only their size.
- **Address**: where something sits in memory, written in hexadecimal.
- **Symbol**: a name for an address, such as `main`.
- **Linker flag**: an option passed to the linker. With `clang` you write `-Wl,` in front, and
  commas stand for spaces: `-Wl,-Map=hello.map` passes `-Map=hello.map` to the linker.

## Background

The linker does three things: it **finds** every symbol a file needs, it **collects** the
sections of every input file, and it **places** them at addresses. A map file is its diary of
step two and three. This is the layout of a small program in memory once it runs:

```text
 low addresses
 +------------------+  <- start of the program image
 | .interp          |  name of the dynamic loader (dynamic programs only)
 +------------------+
 | .text            |  machine code: _start, main, library functions
 +------------------+
 | .rodata          |  constants and strings: "linked!"
 +------------------+
 | .data            |  variables with a starting value
 +------------------+
 | .bss             |  variables that start as zero (no bytes in the file)
 +------------------+
 | heap  ->         |  memory you ask for at run time (grows up)
 |                  |
 | <- stack         |  local variables and return addresses (grows down)
 +------------------+
 high addresses
```

The linker also adds code you never wrote. `_start` is the real first function: it sets things
up and then calls your `main`. It comes from a small startup file the compiler adds, named
`Scrt1.o` on a musl system. You can see it in the map.

LLD, the linker on FenrirOS, and GNU `ld`, the linker on many other systems, draw their map
files differently. The ideas and the `-Wl,-Map=` flag are the same. This lesson shows the LLD
format; on GNU `ld` the columns look different but the sections and the symbols are the same.

## Walkthrough

**Step 1.** Build with a map. `hello.c` prints one line with `printf`:

```console
$ clang -o hello -Wl,-Map=hello.map hello.c
$ ls hello.map
hello.map
```

**Step 2.** Open it. The first line names the columns: the address in memory (VMA), the size, the
alignment, the section it ends in (Out) and where it came from (In), then the symbol:

```text
$ head -3 hello.map
             VMA              LMA     Size Align Out     In      Symbol
             270              270       19     1 .interp
             270              270       19     1         <internal>:(.interp)
```

**Step 3.** Find where `main` went. Each output section is a line that starts at the left, and
the pieces that fill it are indented. This excerpt (musl system, LLD) shows `.text`:

```text
$ grep -n -B7 ' main$' hello.map
             1590             1590       fc    16 .text
             1590             1590       16     4         /lib/../lib64/Scrt1.o:(.text)
             15e0             15e0       2e    16         /usr/lib/clang/23/lib/linux/clang_rt.crtbegin-x86_64.o:(.text)
             15e0             15e0       2e     1                 __do_init
             1610             1610       43    16         /usr/lib/clang/23/lib/linux/clang_rt.crtbegin-x86_64.o:(.text)
             1610             1610       43     1                 __do_fini
             1660             1660       2c    16         /tmp/hello-b40d9d.o:(.text)
             1660             1660       2c     1                 main
```

Read it from the top: the `.text` section starts at address `0x1590` and is `0xfc` (252) bytes.
First comes `Scrt1.o`, the startup code; then two small helpers; then your own object file,
which holds `main` (`0x2c` = 44 bytes at `0x1660`). The answer to "which section holds main" is
the name on the line that begins the block: `.text`.

**Step 4.** Now a static build. The map is much longer, because the library code is inside:

```console
$ clang -static -o hello-static -Wl,-Map=static.map hello.c
```

Count the lines of both maps with `wc -l hello.map static.map`. On FenrirOS the dynamic map has
about 500 lines and the static one about 8,500.

Search the static map for the library code that implements `printf`. On a musl system the
pieces of the library are named inside `libc.a(...)`:

```text
$ grep -n 'printf' static.map | head -3
5:          2010c8   2010c8   100    4   /lib/../lib64/libc.a(vfprintf.lo):(.rodata.printf_core)
83:         203b5c   203b5c     0    4   /lib/../lib64/libc.a(printf.lo):(.text)
```

(`.lo` is musl's name for the object files in its archive.) The static program really does
contain `printf.lo` and `vfprintf.lo`. A dynamic program does not: it only has a note that
`printf` is found in the library at start-up.

To save a yes answer: `grep -q printf static.map && echo yes > has-printf.txt`. The `-q` option
means "say nothing, just set the exit status"; `&&` runs `echo` only if grep found something.

**Step 5.** Sizes. `size` adds up the sections of a program:

```text
$ size hello hello-static
   text    data     bss     dec     hex filename
   1134     480    1969    3583     dff hello
 106392   22568   28432  157392   266d0 hello-static
```

`text` is code and read-only data, `data` and `bss` are as above. The static program has about a
hundred times more code because it carries the library. (On another system the numbers differ.)
Save the report for `hello`: `size hello > sizes.txt`.

## Your task

1. Build `hello` with `hello.map` and `hello-static` with `static.map`.
2. Write the output section of `main` in `section.txt` and `yes` in `has-printf.txt`.
3. Save `size hello` in `sizes.txt`.

## If something goes wrong

- **`hello.map` is missing.** The flag is `-Wl,-Map=hello.map`, with no spaces. Without
  `-Wl,` clang does not know `-Map`.
- **`unknown argument: '-Map=...'`.** Same cause.
- **The map looks different from this lesson.** You may have the GNU linker. Look for the
  line `.text` at the left edge and the object files beneath it: it is the same idea.
- **`has-printf.txt` is missing.** `grep -q` found nothing, so `&&` skipped `echo`. Check that
  the static map exists and that you spelled `printf` right.

## How to know it worked

`hello.map` and `static.map` exist, `section.txt` says `.text`, `has-printf.txt` says `yes`,
and `sizes.txt` exists. Choose Validate my work in the lab menu.

## Further reference

- `man 1 size`; the LLD documentation on `-Map`; `ld --help` for GNU `ld`.
