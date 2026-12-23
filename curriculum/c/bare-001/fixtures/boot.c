/* A bare-metal program for 64-bit RISC-V.
   There is no operating system and no C library.
   The machine is a QEMU "virt" board: a serial port (UART) sits at address 0x10000000;
   writing a byte there sends it to the terminal. */

#define UART_ADDRESS 0x10000000UL

static volatile unsigned char *const uart = (volatile unsigned char *)UART_ADDRESS;

static void put_text(const char *s)
{
    /* TODO 1: send each character of s to the UART, one at a time,
       until you reach the terminating zero byte. Writing to the UART is
       an ordinary assignment: *uart = character; */
    (void)s;
}

void _start(void)
{
    /* TODO 2: send the text "hello from bare metal\n". */
    for (;;) {
        /* nothing left to do: stay here forever */
    }
}
