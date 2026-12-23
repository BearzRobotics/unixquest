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
