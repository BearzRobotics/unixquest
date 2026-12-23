# Raw system calls, with no C library

## What you will learn

- What the C library wrapper really does: it puts numbers in **registers** and runs the
  `syscall` instruction.
- The x86-64 Linux calling convention for system calls.
- How to call the kernel with the library's `syscall()` function, and then with **inline
  assembly** and no library at all.
- What `_start` is, and why the program must exit by itself.

## Before you start

Finish "System calls: talking to the kernel". Assembly is explained here from nothing; you
only copy one short template.

**This lesson is for x86-64 Linux only.** System call numbers and registers depend on the
CPU. On 64-bit ARM, `write` is number 64, not 1, and the registers have other names. The
lab you are using must be x86-64 for this lesson (`uname -m` says `x86_64`).

## Words you will meet

- **Register**: a tiny, very fast storage slot inside the CPU. x86-64 has `rax`, `rdi`,
  `rsi`, `rdx` and more.
- **Assembly**: the human-readable form of machine instructions. `syscall` is one instruction.
- **Inline assembly** (`__asm__`): assembly written inside C code.
- **System call number**: the kernel's numbering of its services: `write` is 1, `exit` is 60.
- **`_start`**: the real first function of a program. The library normally provides it and
  calls `main`; without the library you provide it.
- **Clobber**: a register or memory that an assembly instruction changes, which you tell the
  compiler about.
- **Freestanding**: a program with no C library beneath it.

## Background

On x86-64 Linux a system call follows this convention:

```text
   register   holds
   --------   -----------------------------------------
   rax        the system call NUMBER  (and, afterwards, the RESULT)
   rdi        argument 1
   rsi        argument 2
   rdx        argument 3

   write(1, "raw hello\n", 10)          exit(7)
     rax = 1  (write)                      rax = 60 (exit)
     rdi = 1  (fd)                         rdi = 7  (status)
     rsi = address of the text
     rdx = 10 (length)

   then the instruction   syscall   hands control to the kernel.
   The kernel changes rcx and r11, and puts its answer in rax.
```

A C wrapper like `write()` does exactly this, plus sets `errno`. You can also reach any system
call through the library function `syscall(number, ...)`:

```text
 #include <sys/syscall.h>
 #include <unistd.h>
 syscall(SYS_write, 1, "hi\n", 3);
```

The constants come from `<sys/syscall.h>` and are right for the machine they are compiled
on. Typing the number yourself (as this lesson does) makes it work only on one CPU.

In GCC-style inline assembly, `"a"(number)` means "put this C value in register rax before",
`"D"` is rdi, `"S"` is rsi, `"d"` is rdx, and `"=a"(ret)` means "read rax afterwards into
ret":

```text
   __asm__ volatile ("syscall"                  <- the instruction
                     : "=a"(ret)                <- outputs: rax -> ret
                     : "a"(number), "D"(a), "S"(b), "d"(c)   <- inputs
                     : "rcx", "r11", "memory"); <- what the kernel may change
```

## Walkthrough

**Step 1.** Read `raw.c`. `_start` makes two calls: write, then exit with status 7. There is
no `#include`, no `main` and no `printf`.

**Step 2.** Build it before filling in the function. `-nostdlib` means "link no C library",
and `-static` means one self-contained file:

```text
$ clang -nostdlib -static -o raw raw.c
$ ./raw
Segmentation fault
```

Nothing is printed and the program crashes: `syscall3` returned without calling the kernel,
so `_start` ran off its end. There is no library to catch that. A program with no C library
must always end with an exit call.

**Step 3.** Fill in `syscall3` with the template from the Background section:

```text
static long syscall3(long number, long a, long b, long c)
{
    long ret;
    __asm__ volatile ("syscall"
                      : "=a"(ret)
                      : "a"(number), "D"(a), "S"(b), "d"(c)
                      : "rcx", "r11", "memory");
    return ret;
}
```

**Step 4.** Build and run:

```text
$ clang -nostdlib -static -o raw raw.c
$ ./raw || true
raw hello
```

The program leaves with status 7 because it called `exit(7)` itself. Status 7 counts as a
failure to your shell, and DKSH would stop a script there, so `|| true` lets it carry on.

**Step 5.** Check that there is no library underneath. A normal program needs the C library;
this one needs nothing. Count the NEEDED lines:

```text
$ readelf -d raw | awk '/NEEDED/ { n++ } END { print n + 0 }'
0
```

**Step 6 (optional).** `strace` shows what the kernel saw. There are only two calls:

```text
$ strace ./raw
execve("./raw", ["./raw"], ...) = 0
write(1, "raw hello\n", 10raw hello
)            = 10
exit(7)                                 = ?
+++ exited with 7 +++
```

(`execve` is how the shell started the program.) Compare with a program that uses `printf`:
many more calls happen before `main`, all made by the library.

## Your task

1. Fill in `syscall3` in `raw.c`.
2. Build it: `clang -nostdlib -static -o raw raw.c`.
3. `./raw > out.txt || true`
4. `readelf -d raw | awk '/NEEDED/ { n++ } END { print n + 0 }' > needed.txt`

## If something goes wrong

- **`Segmentation fault`.** `syscall3` did not run exit. Check that you filled it in, and that
  the numbers in `_start` are 1 and 60.
- **`out.txt` is empty.** `syscall3` returned without executing `syscall`.
- **`undefined symbol: main`** or crt errors. You forgot `-nostdlib`.
- **`error: ... constraint`.** A typo in the asm template; compare character by character.
- **A different CPU.** On ARM the instruction is `svc 0` and the numbers differ: not this lesson.

## How to know it worked

`raw` exists, `out.txt` holds `raw hello`, and `needed.txt` holds 0. Choose Validate my work
in the lab menu.

## Further reference

- `man 2 syscall` (the architecture table), `man 2 write`, `man 2 exit`.
- The kernel's list of x86-64 system calls: `arch/x86/entry/syscalls/syscall_64.tbl` in the
  Linux source.
