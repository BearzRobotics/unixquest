# Bare metal: C with no operating system

## What you will learn

- What **bare metal** programming is: your program is the only software on the machine.
- What a **freestanding** C program is, and why there is no `printf`.
- How **memory-mapped input/output** lets you talk to hardware with ordinary pointers, and why
  `volatile` matters.
- What a **linker script** does: it decides where each part of the program sits in memory.
- How to build a bare-metal image with `clang` and `lld`, and how to inspect it.

## Before you start

Finish "Cross compiling" and "Raw system calls". You know targets, object files, `readelf`,
and that a program can run without the C library.

## Words you will meet

- **Bare metal**: running directly on the hardware, with no operating system.
- **Freestanding**: C without the standard library. Only the language itself is there.
- **Memory-mapped I/O**: hardware devices appear as special addresses. Reading or writing
  that address talks to the device.
- **UART**: a serial port. A byte written to its register is sent out.
- **`volatile`**: tells the compiler "this memory can change or have side effects; do not
  skip or reorder my accesses".
- **Linker script**: a text file that tells the linker how to arrange sections in memory.
- **Entry point**: the address where the CPU starts running.
- **Image**: the finished program, ready to be loaded into the machine's memory.
- **RAM base**: the first address of RAM. On the QEMU `virt` RISC-V board it is `0x80000000`.

## Background

With no operating system there is nobody to load your program or start `main`. The hardware
jumps to a fixed address, and your code must already be there:

```text
   address               what is there
   0x00000000 ...        (other devices, boot ROM)
   0x10000000            UART register   <- write a byte: it appears on the terminal
   ...
   0x80000000  .text     your code starts here   <- the CPU begins here (_start)
               .rodata   constants, such as the text "hello from bare metal"
               .data     variables with starting values
               .bss      variables that start as zero
   ...                   (free RAM)
```

Three things you rely on every day are **gone**:

```text
 printf, malloc, files   -> no C library: you write bytes to hardware yourself
 main() being called     -> no startup code: you provide _start
 someone to exit to      -> the program must loop forever, or halt
```

The UART "driver" here is one line. The register is a plain address, so write through a
pointer. `volatile` stops the compiler from deleting the stores because "nobody reads them":

```text
 static volatile unsigned char *const uart = (volatile unsigned char *)0x10000000UL;
 *uart = 'A';      /* the terminal shows an A */
```

The **linker script** places the code at the address where the CPU will look. Without it the
linker would choose an address for a normal operating system, and the hardware would run
nothing at all at `0x80000000`.

## Walkthrough

**Step 1.** Read `boot.c` and `link.ld`. There are three TODOs.

**Step 2.** `put_text` walks the string until the terminating zero (you did this with
strings):

```text
static void put_text(const char *s)
{
    while (*s != '\0') {
        *uart = (unsigned char)*s;
        s++;
    }
}
```

**Step 3.** In `_start`, call it:

```text
    put_text("hello from bare metal\n");
```

**Step 4.** In `link.ld`, set the start address (TODO 3):

```text
    . = 0x80000000;
```

The dot is the **location counter**: "where the next thing goes". Everything after it is placed
from that address on.

**Step 5.** Build. The options say: for 64-bit RISC-V, a basic instruction set, code that works
at high addresses (`medany`), no library and no startup files, link with `lld` and our script:

```text
$ clang --target=riscv64-unknown-elf -march=rv64imac -mabi=lp64 -mcmodel=medany -ffreestanding -nostdlib -fuse-ld=lld -Wl,-T,link.ld -o boot.elf boot.c
$ file boot.elf
boot.elf: ELF 64-bit LSB executable, UCB RISC-V, RVC, soft-float ABI, version 1 (SYSV), statically linked, not stripped
```

`-mcmodel=medany` matters: the default model assumes code in the lowest 2 GiB, and a program at
`0x80000000` fails to link with "relocation R_RISCV_HI20 out of range".

**Step 6.** Check the layout. The entry point and the machine:

```text
$ readelf -h boot.elf | awk '/Entry point/ { print $NF }'
0x80000000
$ readelf -h boot.elf | awk '/Machine:/ { print $NF }'
RISC-V
```

Save them: `... > entry.txt` and `... > machine.txt`. The `size` command shows how small it is:
a few dozen bytes.

**Step 7.** Look for your text inside the image:

```text
$ grep -q 'hello from bare metal' boot.elf && echo yes > has-text.txt
```

**Step 8 (only where installed).** If the emulator `qemu-system-riscv64` is available you can
really run it, with no operating system:

```text
$ qemu-system-riscv64 -machine virt -nographic -bios none -kernel boot.elf
hello from bare metal
```

(Press Ctrl-A then X to leave QEMU.) The lab does not require QEMU and the validation does not
run your program: it checks the build and the layout. The output above is shown for systems that
have QEMU; it was not run inside the lab.

## Your task

1. Complete `boot.c` and `link.ld`.
2. Build `boot.elf` with the command from Step 5.
3. Save the entry address in `entry.txt` and the machine in `machine.txt`.
4. Write `yes` in `has-text.txt` if the text is inside `boot.elf`.

## If something goes wrong

- **`relocation R_RISCV_HI20 out of range`.** Add `-mcmodel=medany`.
- **`entry.txt` shows `0x10000` or another address.** The `. = 0x80000000;` line is missing from
  the linker script, or it is placed after the sections.
- **`has-text.txt` is missing.** The text was not in `boot.c`, or `grep` found nothing.
- **`undefined symbol: _start`.** The function must be called `_start` exactly.
- **`error: unknown target`.** Check the `--target=` spelling.
- **With QEMU, nothing appears.** Without `volatile` the compiler may remove the writes.

## How to know it worked

`boot.elf` exists, `entry.txt` holds `0x80000000`, `machine.txt` holds `RISC-V` and
`has-text.txt` holds `yes`. Choose Validate my work in the lab menu.

## Further reference

- `ld.lld` and GNU ld linker script documentation; the RISC-V ELF psABI;
  the QEMU "virt" machine documentation.
