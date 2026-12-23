/* A program with no C library at all: it asks the kernel directly.
   x86-64 Linux only. */

static long syscall3(long number, long a, long b, long c)
{
    /* TODO: run the system call with this number and these three arguments with the
       "syscall" instruction, and return the kernel's answer.
       The lesson shows the inline assembly. */
    (void)number;
    (void)a;
    (void)b;
    (void)c;
    return -1;
}

void _start(void)
{
    syscall3(1, 1, (long)"raw hello\n", 10);   /* write(1, "raw hello\n", 10) */
    syscall3(60, 7, 0, 0);                      /* exit(7) */
}
