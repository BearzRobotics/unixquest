# System calls: talking to the kernel

## What you will learn

- What a **system call** is and why a program cannot touch files or the screen by itself.
- The four calls behind most file work: `open`, `read`, `write` and `close`.
- What a **file descriptor** is, and why 0, 1 and 2 are special.
- How errors are reported: a return value of -1 and the variable `errno`.
- That `printf` and `fopen` are wrappers built on these calls.

## Before you start

Finish "Strings: arrays of characters". You use `clang` and read C code with pointers.

## Words you will meet

- **Kernel**: the core of the operating system. It owns the hardware and all files.
- **System call** (syscall): a request from a program to the kernel, such as "write these bytes".
  A program cannot do these things itself.
- **Wrapper**: a small C function from the C library that makes one system call for you.
  `write()` in C is a wrapper around the kernel's write system call.
- **File descriptor**: a small whole number that names an open file. The kernel hands it out
  when you `open` and you give it back with `close`.
- **Standard streams**: descriptors every program starts with: **0** standard input,
  **1** standard output, **2** standard error.
- **`errno`**: a variable the C library sets to say why the last call failed. `ENOENT` (2) is
  "no such file".
- **Buffer**: a block of memory that holds the bytes being moved.
- **`ssize_t`**: a signed whole number; `read` and `write` return it. -1 means error.

## Background

Your program runs in **user space**. It can compute, but anything outside itself, files,
the screen, the network, other programs, needs the kernel. A system call is how you ask:

```text
   your program (user space)                      kernel
  +--------------------------+                +--------------------+
  | write(1, "hi\n", 3);     |                |                    |
  |    |                     |   syscall      |  look at fd 1,     |
  |    v                     |  ----------->  |  copy 3 bytes to   |
  |  C library wrapper       |                |  the terminal      |
  |  (puts the numbers in    |  <-----------  |  return 3          |
  |   registers, traps)      |    result      |                    |
  +--------------------------+                +--------------------+
```

The file descriptor table of one program looks like this after `open("tiny.txt", O_RDONLY)`:

```text
   fd   what it names
   0    standard input   (keyboard or a pipe)
   1    standard output  (the screen, or a file after  >  )
   2    standard error   (the screen, or a file after  2> )
   3    tiny.txt         <- what open() just returned
```

This is why `./mycat tiny.txt > result.txt` works: the shell makes descriptor 1 point at
`result.txt` before your program starts, and your program just writes to 1.

The calls and their meaning (all return -1 on error and set `errno`):

```text
 int     open(const char *path, int flags);     /* returns a new fd, or -1 */
 ssize_t read(int fd, void *buf, size_t count);   /* bytes read; 0 = end of file */
 ssize_t write(int fd, const void *buf, size_t count); /* bytes written */
 int     close(int fd);
```

`read` may return **fewer** bytes than you asked for, and `write` can too. A careful program
loops. `read` returning 0 means "end of file", not an error.

## Walkthrough

**Step 1.** Read `mycat.c` and `tiny.txt`. The four TODO comments are the four jobs.

**Step 2.** Build the unfinished program. It does nothing yet:

```console
$ clang -Wall -Wextra -o mycat mycat.c
$ ./mycat tiny.txt
```

**Step 3.** Complete the usage check (TODO 1). Standard error is descriptor 2, so error
messages do not mix with real output:

```text
    if (argc != 2) {
        static const char usage[] = "usage: mycat FILE\n";
        write(2, usage, sizeof usage - 1);
        return 2;
    }
```

`sizeof usage - 1` is the length without the terminating zero byte.

**Step 4.** Open the file (TODO 2). A failure is a negative descriptor:

```text
    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        write(2, "mycat: cannot open ", 19);
        write(2, argv[1], strlen(argv[1]));
        write(2, "\n", 1);
        return 1;
    }
```

**Step 5.** Copy in pieces (TODO 3 and 4). Declare `char buf[4096]; ssize_t n;` at the top
of `main`:

```text
    while ((n = read(fd, buf, sizeof buf)) > 0) {
        if (write(1, buf, (size_t)n) != n) {
            return 1;
        }
    }
    close(fd);
    return n < 0 ? 1 : 0;
```

The loop stops when `read` returns 0 (end of file) or -1 (error). Write exactly `n` bytes,
not `sizeof buf`.

**Step 6.** Build and try it. The error test uses `|| true`, because the program correctly
exits with status 1 and your shell may stop at a failing command:

```text
$ clang -Wall -Wextra -o mycat mycat.c
$ ./mycat tiny.txt > result.txt
$ cat result.txt
one
two
three
$ ./mycat nope.txt 2> error.txt || true
$ cat error.txt
mycat: cannot open nope.txt
```

`2>` sends descriptor 2 to a file. Message on `error.txt`, nothing on `result.txt`.

**Step 7 (optional).** If `strace` is installed it shows the system calls a program makes:

```text
$ strace -e trace=openat,read,write,close ./mycat tiny.txt > /dev/null
openat(AT_FDCWD, "tiny.txt", O_RDONLY) = 3
read(3, "one\ntwo\nthree\n", 4096)     = 14
write(1, "one\ntwo\nthree\n", 14)      = 14
read(3, "", 4096)                      = 0
close(3)                               = 0
```

Your `open` became `openat` (a newer call the library prefers). The first `read` got all 14
bytes; the second got 0: end of file. `printf` would also end in a `write`.

## Your task

1. Complete the four TODOs in `mycat.c` and build `mycat`.
2. `./mycat tiny.txt > result.txt`
3. `./mycat nope.txt 2> error.txt || true`

## If something goes wrong

- **`result.txt` is empty.** The loop never ran: check `read(fd, ...)` and that `fd` is the
  value `open` returned.
- **`result.txt` has extra garbage.** You wrote `sizeof buf` bytes, not `n`.
- **`error.txt` is empty and the message is on the screen.** You wrote to descriptor 1; use 2.
- **`warning: ignoring return value of 'write'`.** Harmless here; check the result if you can.
- **`mycat: cannot open tiny.txt`.** Run it in the folder that has the file.

## How to know it worked

`mycat` exists, `result.txt` equals `tiny.txt`, and `error.txt` holds the one message. Choose
Validate my work in the lab menu.

## Further reference

- `man 2 open`, `man 2 read`, `man 2 write`, `man 2 close`, `man 3 errno`, `man 1 strace`.
- Section 2 of the manual is "system calls"; section 3 is "library functions".
