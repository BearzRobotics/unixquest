# Debugging with gdb and lldb

## What you will learn

- What a **debugger** is and why `printf` is not the only way to find a bug.
- How to build a program the debugger can understand (`-g`).
- How to stop at a line, look at variables and the call stack, and step.
- That `gdb` and `lldb` do the same jobs with different commands.

## Before you start

Finish "Map files". You can compile with `clang`, and you know what a function call is.

## Words you will meet

- **Debugger**: a program that runs another program under its control, so you can stop it and
  look inside. This lesson uses `gdb` (the GNU debugger) and `lldb` (the LLVM debugger); FenrirOS
  has both.
- **Debug information**: extra data in the executable that links machine code back to source
  lines and variable names. `-g` asks the compiler to add it.
- **Breakpoint**: a place where the debugger stops the program.
- **Stack**: the memory where each running function keeps its local variables. A call adds a
  **frame**; a return removes it.
- **Backtrace** (`bt`): the list of frames, newest first: who called whom.
- **Step**: run one line of source (`next` skips over calls, `step` goes into them).
- **Batch mode**: run the debugger's commands from the command line, print, and exit.
- **Optimisation**: the compiler rearranging code to make it faster. `-O0` turns that off so
  the code looks like the source.

## Background

A debugger is a remote control for a running program:

```text
   you                debugger                 your program
  +------+  commands  +--------+   stops,    +---------------+
  | type | ---------> | gdb or | ---------> | counter        |
  |  bt  |            | lldb   |  reads its  |  line 14       |
  |      | <--------- |        | <---------  |  answer = 120  |
  +------+   answers  +--------+   memory    +---------------+
```

The program in this lesson calls a function that calls itself. This is **recursion**: `fact(5)`
is `5 * fact(4)`, down to `fact(1)`. Each call has its own `n`. At the deepest point the stack
looks like this (the top is the newest frame):

```text
   +--------------------+
   | fact   n = 1       |  <- frame #0, running now
   +--------------------+
   | fact   n = 2       |  frame #1, waiting for fact(1) to return
   +--------------------+
   | fact   n = 3       |  frame #2
   +--------------------+
   | fact   n = 4       |  frame #3
   +--------------------+
   | fact   n = 5       |  frame #4
   +--------------------+
   | main   answer = ?  |  frame #5, waiting for fact(5)
   +--------------------+
```

## Walkthrough

**Step 1.** Read `counter.c` with line numbers (`cat -n counter.c`). The line `int answer =
fact(5);` is line 13 and `printf` is line 14.

**Step 2.** Build with debug information and no optimisation:

```console
$ clang -g -O0 -o counter counter.c
$ ./counter
120
```

**Step 3.** Start the debugger and stop at the `printf` line. In **gdb** (interactive):

```text
$ gdb ./counter
(gdb) break counter.c:14
(gdb) run
Breakpoint 1, main () at counter.c:14
14	    printf("%d\n", answer);
(gdb) print answer
$1 = 120
(gdb) quit
```

In **lldb** the same session is:

```text
$ lldb ./counter
(lldb) breakpoint set --file counter.c --line 14
(lldb) run
(lldb) print answer
(int) $0 = 120
(lldb) quit
```

Both have short forms: `b`, `r`, `p`, `bt`, `n`, `c`, `q`.

**Step 4.** The commands can be given on the command line, which is handy in scripts. gdb:
`-batch` runs and exits, and each `-ex` is one command. The line starting `$1 = ` is the answer:

```console
$ gdb -batch -ex 'break counter.c:14' -ex run -ex 'print answer' ./counter 2>&1 | grep '^\$1'
$1 = 120
```

For lldb the batch flags are `-b` and `-o`:

```text
$ lldb -b -o 'b counter.c:14' -o run -o 'p answer' ./counter | grep 'answer'
(int) $0 = 120
```

You need only the number: `cut`, `sed` or `awk` can trim the line to `120`.

**Step 5.** A conditional breakpoint stops only when a condition is true. Stop in `fact` when
`n` is 1 and print the backtrace:

```text
$ gdb -batch -ex 'break fact if n == 1' -ex run -ex bt ./counter 2>&1 | grep '^#'
#0  fact (n=1) at counter.c:5
#1  0x... in fact (n=2) at counter.c:8
#2  0x... in fact (n=3) at counter.c:8
#3  0x... in fact (n=4) at counter.c:8
#4  0x... in fact (n=5) at counter.c:8
#5  0x... in main () at counter.c:13
```

Six frames: five calls of `fact` and `main`. (lldb prints `frame #0:` and so on, and also shows a
few frames below `main` that belong to the C library. Count down to `main` only.)

## Your task

1. Build `counter` with `-g -O0`.
2. Use a debugger to find the value of `answer` at line 14, and write it in `answer.txt`.
3. Use a debugger to count the backtrace frames at `fact(1)`, down to `main`, and write the
   number in `depth.txt`.

## If something goes wrong

- **`No symbol table is loaded` or `no debugging symbols`.** The program was built without
  `-g`. Build again with `-g -O0`.
- **`No symbol "answer" in current context`.** The program is not stopped inside `main`, or
  the line number is wrong. `cat -n counter.c` shows the line numbers.
- **Values show `<optimized out>`.** The program was built with optimisation. Use `-O0`.
- **The debugger prints warnings about `debuginfod` or missing source files for the C library.**
  Ignore them. Add `2>&1 | grep` or `2>/dev/null` to hide them.
- **`ptrace: Operation not permitted`.** The system forbids debugging here. The lesson cannot be
  done in that lab; ask for help from the person who runs the computer.

## How to know it worked

`counter` exists, `answer.txt` holds `120`, and `depth.txt` holds `6`. Choose Validate my work
in the lab menu.

## Further reference

- `man 1 gdb`, `man 1 lldb`; the GDB to LLDB command map
  (https://lldb.llvm.org/use/map.html).
