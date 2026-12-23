# Cross compiling: building for another CPU

## What you will learn

- What **cross compiling** is: building a program on one kind of computer to run on another.
- What a **target** is, and how `clang --target=...` selects one.
- How to prove what CPU an object file is for (`readelf -h`).
- How the target changes things such as the size of a pointer (32-bit and 64-bit).
- What is needed to go from an object file to a program you can run (sysroot, linker).

## Before you start

Finish "Static and dynamic linking". You know compiling and linking are separate steps, and
that `clang -c` stops after compiling.

## Words you will meet

- **Host**: the computer you build on. **Target**: the computer the result is meant for.
- **Cross compiler**: a compiler that produces code for a target other than its host. `clang`
  is one by design: it can produce code for every CPU it was built with.
- **Target triple**: a name for a target, such as `aarch64-linux-gnu`: CPU, (vendor,)
  operating system, and the C library flavour (`gnu` = glibc, `musl`, or `elf` for none).
- **Architecture**: the CPU family: x86-64, AArch64 (64-bit ARM), RISC-V, and so on.
- **ELF header**: the first bytes of a program or object file. It says which CPU it is for.
- **Sysroot**: a folder that holds the target's headers and libraries (`stdio.h`, `libc`).
  You need one to build a whole program for another system.
- **Predefined macro**: a value the compiler defines for you, such as `__SIZEOF_POINTER__`.

## Background

A program is machine code for **one** kind of CPU. An x86-64 program cannot run on an ARM
phone, and the reverse. To make an ARM program on an x86-64 desk computer you cross compile:

```text
   t.c  (the same C source)
     |
     +--- clang                                    --> x86-64 object   (host)
     |
     +--- clang --target=aarch64-linux-gnu         --> AArch64 object  (ARM 64-bit)
     |
     +--- clang --target=riscv64-unknown-elf       --> RISC-V object
     |
     +--- clang --target=armv7a-linux-gnueabihf    --> 32-bit ARM object
```

Compiling a file to an object (`-c`) needs only the compiler. Making a runnable program needs
three more things for the target: its **headers**, its **C library**, and a **linker** that
understands its format. `clang` finds them through a `--sysroot=DIR` and `-fuse-ld=lld`.
This lesson stops at objects, which you can inspect completely; the last section outlines the rest.

The target changes the language itself: on 32-bit ARM a pointer and a `long` are 4 bytes; on
64-bit ARM they are 8. The compiler tells you with predefined macros. `-dM -E` means
"print all macros, then stop":

```text
$ clang --target=armv7a-linux-gnueabihf -dM -E -x c /dev/null | awk '/__SIZEOF_POINTER__/ { print $3 }'
4
```

## Walkthrough

**Step 1.** Which CPUs does your `clang` know? `clang --print-targets` lists them. (The
list is long: x86, ARM, AArch64, RISC-V, MIPS, WebAssembly, and more.)

**Step 2.** Build the same file for 64-bit ARM, without linking:

```console
$ clang --target=aarch64-linux-gnu -c -o arm.o t.c
$ file arm.o
arm.o: ELF 64-bit LSB relocatable, ARM aarch64, version 1 (SYSV), not stripped
```

(`file`'s exact wording can differ between systems.) You cannot run `arm.o` here: it is for
a different CPU. `./arm.o` would not even start.

**Step 3.** Ask the ELF header which machine it is for, and keep only the last word:

```console
$ readelf -h arm.o | awk '/Machine:/ { print $NF }'
AArch64
```

`$NF` is awk's "last field". Save it: `... > arm.txt`.

**Step 4.** Now 64-bit RISC-V. The triple `riscv64-unknown-elf` means "no operating
system" (bare metal):

```console
$ clang --target=riscv64-unknown-elf -c -o rv.o t.c
$ readelf -h rv.o | awk '/Machine:/ { print $NF }'
RISC-V
```

Save it in `rv.txt`.

**Step 5.** Compare with your own machine. Plain `clang -c t.c` gives an x86-64 object, and
`readelf -h` shows `X86-64` for it.

**Step 6.** Pointer sizes. 64-bit ARM:

```console
$ clang --target=aarch64-linux-gnu -dM -E -x c /dev/null | awk '/__SIZEOF_POINTER__/ { print $3 }'
8
```

and 32-bit ARM `--target=armv7a-linux-gnueabihf` prints `4`. Save them in `ptr64.txt` and
`ptr32.txt`. This is why code that stores a pointer in an `int` breaks when moved to 64-bit:
the pointer needs 8 bytes.

**Step 7 (not run in the lab).** To build a whole program you add a sysroot and linker. The
recipe looks like this; it needs the target's `libc` installed, so it is described rather than
run here:

```text
$ clang --target=aarch64-linux-gnu --sysroot=/opt/aarch64-sysroot -fuse-ld=lld -o hello hello.c
```

And to run it without the hardware you can use an emulator such as `qemu-aarch64` (user-mode
emulation). Both are optional extras and are not present in every lab.

## Your task

1. Make `arm.o` and `rv.o` from `t.c` with the right `--target`.
2. Save each object's machine name in `arm.txt` and `rv.txt`.
3. Save the pointer size for 64-bit ARM in `ptr64.txt` and for 32-bit ARM in `ptr32.txt`.

## If something goes wrong

- **`error: unknown target triple`.** A typo in `--target`. Copy it from this page.
- **`error: ... 'stdio.h' file not found`** if you add `#include <stdio.h>`. Cross
  compiling needs the target's headers (the sysroot); the lab has none. Keep `t.c` as it is.
- **`arm.txt` says `X86-64`.** You forgot `--target=`; you built for the host.
- **`readelf: Error: Not an ELF file`.** The compile failed; look at the error first.
- **`clang: error: unable to execute command`.** Rare: this `clang` was built without that
  CPU. `clang --print-targets` shows which it has.

## How to know it worked

`arm.o` and `rv.o` exist and the four text files contain `AArch64`, `RISC-V`, `8` and `4`.
Choose Validate my work in the lab menu.

## Further reference

- `clang --help`; the LLVM page "Cross-compilation using Clang";
  `man 1 readelf`.
