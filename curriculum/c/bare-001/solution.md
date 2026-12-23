# Solution

`boot.c`:

```text
/* A bare-metal program for 64-bit RISC-V.
   There is no operating system and no C library. */

#define UART_ADDRESS 0x10000000UL

static volatile unsigned char *const uart = (volatile unsigned char *)UART_ADDRESS;

static void put_text(const char *s)
{
    while (*s != '\0') {
        *uart = (unsigned char)*s;
        s++;
    }
}

void _start(void)
{
    put_text("hello from bare metal\n");
    for (;;) {
    }
}
```

In `link.ld`, inside `SECTIONS { ... }` before `.text`:

```text
    . = 0x80000000;
```

```text
$ clang --target=riscv64-unknown-elf -march=rv64imac -mabi=lp64 -mcmodel=medany -ffreestanding -nostdlib -fuse-ld=lld -Wl,-T,link.ld -o boot.elf boot.c
$ readelf -h boot.elf | awk '/Entry point/ { print $NF }' > entry.txt
$ readelf -h boot.elf | awk '/Machine:/ { print $NF }' > machine.txt
$ grep -q 'hello from bare metal' boot.elf && echo yes > has-text.txt
```
