# Values, types and loops

## What you will learn

- What a **variable** and a **type** are, and the types you meet first: `int`, `char`, `double`.
- How many bytes each type takes on this computer, and how to ask with `sizeof`.
- How `printf` turns values into text, with `%d`, `%c`, `%s`, `%f` and `%x`.
- How a `for` loop repeats work, and how to turn on the compiler's warnings.

## Before you start

Finish "Your first C program". You should be able to compile a file with `clang -o NAME FILE.c`
and run it with `./NAME`.

## Words you will meet

- **Variable**: a named place in memory that holds a value, such as `int count = 3;`.
- **Type**: what kind of value a variable holds, and so how much memory it takes.
- **Byte**: eight bits, the unit memory is counted in. A `char` is one byte.
- **Format string**: the first argument of `printf`, with `%` marks that say where the values go
  and how to show them.
- **Loop**: code that runs again and again while a condition holds.
- **Expression**: a piece of code that has a value, such as `i * i`.
- **Warning**: a message from the compiler about code that is legal but probably wrong. The
  program still builds.
- **Integer division**: dividing two whole numbers gives a whole number. `7 / 2` is `3`.

## Background

C makes you say what kind of value every variable holds. The compiler uses that to decide how
much memory to set aside and which machine instructions to use.

| Type | Holds | Size on 64-bit Linux | Example |
| --- | --- | --- | --- |
| `char` | one byte, usually a letter | 1 byte | `char c = 'A';` |
| `short` | a small whole number | 2 bytes | `short s = 300;` |
| `int` | a whole number | 4 bytes | `int n = 42;` |
| `long` | a bigger whole number | 8 bytes | `long big = 3000000000;` |
| `double` | a number with a fraction | 8 bytes | `double pi = 3.14159;` |
| `void *` | a memory address (a pointer) | 8 bytes | you meet it later |

The sizes are **not** the same everywhere. C only promises `char` is one byte and that the
others are not smaller than the one before. On a 32-bit machine `long` is 4 bytes. That is why
code asks `sizeof` instead of guessing. The table shows 64-bit Linux, which musl and glibc both
use on a PC. This lesson's checks assume it.

`printf` builds text from a **format string**. Each `%` mark takes the next argument:

| Mark | Shows | `printf` call | Prints |
| --- | --- | --- | --- |
| `%d` | an `int` in decimal | `printf("%d\n", 42)` | `42` |
| `%c` | a `char` as a letter | `printf("%c\n", 65)` | `A` |
| `%s` | a string | `printf("%s\n", "hi")` | `hi` |
| `%f` | a `double` | `printf("%f\n", 2.5)` | `2.500000` |
| `%x` | a number in hexadecimal | `printf("%x\n", 255)` | `ff` |
| `%zu` | a size, like `sizeof` gives | `printf("%zu\n", sizeof(int))` | `4` |

Here is how an `int` sits in memory, four bytes next to each other (the value 258 is
`0x00000102`; this computer stores the low byte first, which is called little-endian):

```text
 address:   0x1000   0x1001   0x1002   0x1003
          +--------+--------+--------+--------+
 int n =  |  0x02  |  0x01  |  0x00  |  0x00  |     n = 258
          +--------+--------+--------+--------+
            lowest                      highest
            byte                        byte
```

## Walkthrough

**Step 1.** The file `sizes.c` prints the size of each type. Compile it and run it:

```console
$ clang -o sizes sizes.c
$ ./sizes
char   1
short  2
int    4
long   8
double 8
void*  8
```

Save the output: `./sizes > sizes.txt`.

**Step 2.** Look at `squares.c`. It has a `for` loop with three parts between the brackets:

```text
for (int i = 1; i <= 5; i++) {
     ^^^^^^^^^   ^^^^^^^  ^^^
     start       keep     after each
                 going    turn
}
```

`int i = 1` starts a counter. The loop runs the body while `i <= 5` is true. After every turn
`i++` adds one. Run it as it is and it prints 1 to 5:

```console
$ clang -o squares squares.c
$ ./squares
1
2
3
4
5
```

**Step 3.** To print the squares, change `i` in the `printf` call to `i * i`. With `sed`:

```console
$ sed -i 's/, i);/, i * i);/' squares.c
$ clang -o squares squares.c
$ ./squares
1
4
9
16
25
```

Save it with `./squares > squares.txt`.

**Step 4.** Ask the compiler for help. `-Wall -Wextra` turns on its warnings. Always use them
while you learn: they find many mistakes before you run anything.

```console
$ clang -Wall -Wextra -o checked squares.c
```

Nothing printed means no warnings. Try breaking the file to see one: change `%d` to `%s` in a
copy and compile the copy. The warning says the format and the argument do not match.

## Your task

1. Compile `sizes.c`, run it and save the output in `sizes.txt`.
2. Change `squares.c` so it prints the squares, compile it, run it and save the output in
   `squares.txt`.
3. Compile `squares.c` again with `-Wall -Wextra`, naming the program `checked`.

## If something goes wrong

- **`squares.txt` shows 1 to 5.** You ran the old program. Compile again after changing the file.
- **`error: expected ';'`** A line is missing its semicolon. The message gives the line number.
- **`warning: format specifies type 'int' but the argument has type ...`.** The `%` mark and
  the value do not match. `%d` is for `int`, `%f` for `double`, `%s` for text.
- **Integer division.** `7 / 2` is `3`, not `3.5`. If you need the fraction, one side must be a
  `double`, such as `7 / 2.0`.
- **Different sizes on your computer.** On a 32-bit system `long` and `void*` are 4. These
  lessons assume 64-bit, like most computers today.

## How to know it worked

`sizes.txt` lists six sizes, `squares.txt` holds the five squares, and `checked` exists. Choose
Validate my work in the lab menu.

## Further reference

- `man 3 printf` for every format mark; `man 1 clang` for `-Wall` and `-Wextra`.
