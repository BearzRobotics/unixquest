# Reading and writing files with stdio

## What you will learn

- The C library's **stdio** functions: `fopen`, `fgets`, `sscanf`, `fprintf`, `fclose`.
- How a `FILE *` differs from the file descriptors of the system-call lesson.
- How to read a text file one line at a time, and pick numbers and words out of each line.
- How to write a file, and why you must check every `fopen`.
- How to send errors to **stderr**, apart from normal output.

## Before you start

Finish "Strings: arrays of characters" and "System calls: talking to the kernel".

## Words you will meet

- **stdio**: the "standard input/output" part of the C library (`<stdio.h>`).
- **`FILE *`**: a handle for an open file. It wraps a file descriptor and adds a **buffer**.
- **Buffering**: stdio collects data and hands it to the kernel in bigger pieces, so it makes
  fewer system calls than raw `read` and `write`.
- **`stdin`, `stdout`, `stderr`**: the three `FILE *` for descriptors 0, 1 and 2.
- **Mode**: how you open: `"r"` read, `"w"` write (creates or **empties** the file),
  `"a"` append.
- **`fgets(buf, size, f)`**: read one line, at most `size - 1` characters, and end it with `\0`.
  It returns `NULL` at the end of the file.
- **`sscanf(text, format, ...)`**: pick values out of a string. It returns how many it found.
- **Format string**: the quoted pattern for `printf` and `scanf`, such as `"%31s %d"`.
- **EOF**: end of file.

## Background

`printf` is `fprintf(stdout, ...)`. Reading a text file is a loop that takes one line at a
time, and each line is an ordinary string you can pick apart:

```text
   scores.txt on disk             what the loop sees
  +----------------------+
  | # scores for the week|  line 1:  "# scores for the week\n"   sscanf finds 1 item: skip it
  | alice 90             |  line 2:  "alice 90\n"                sscanf finds 2 items: name=alice score=90
  | bob 72               |  line 3:  "bob 72\n"
  | carol 85             |  ...
  | dave 60              |
  +----------------------+

   fopen("scores.txt","r") --> FILE * --> fgets --> line --> sscanf --> name, score
```

`"%31s %d"` means: read a word of at most 31 characters (the limit protects a 32-byte buffer;
one byte is for the `\0`), skip spaces, read a whole number. `sscanf` returns **2** when both
were found. The comment line gives only the word `#` and then fails to read a number, so it
returns 1: the check `!= 2` skips it.

Keep errors off the normal output. A program whose result is piped to another program must not mix
messages into it. `fprintf(stderr, ...)` writes to descriptor 2, which the shell can redirect
separately with `2>`.

Always check `fopen`: it returns `NULL` when the file does not exist or cannot be opened.
Using that `NULL` crashes the program.

## Walkthrough

**Step 1.** Read `scores.txt` and `report.c`. The five TODOs are in order.

**Step 2.** The unfinished program builds and prints nothing:

```console
$ clang -Wall -Wextra -o report report.c
$ ./report scores.txt
```

**Step 3.** Start with the beginning: declare the variables, check the arguments, open the file.

```text
    char line[128];
    char name[32];
    char best_name[32] = "";
    int score;
    int count = 0;
    int total = 0;
    int best = -1;

    if (argc != 2) {
        fprintf(stderr, "usage: report FILE\n");
        return 2;
    }
    FILE *in = fopen(argv[1], "r");
    if (in == NULL) {
        fprintf(stderr, "report: cannot open %s\n", argv[1]);
        return 1;
    }
```

**Step 4.** The loop. `fgets` returns `NULL` at the end:

```text
    while (fgets(line, sizeof line, in) != NULL) {
        if (sscanf(line, "%31s %d", name, &score) != 2) {
            continue;
        }
        count++;
        total += score;
        if (score > best) {
            best = score;
            strcpy(best_name, name);
        }
    }
    fclose(in);
```

`&score` is the address of `score`: `sscanf` writes the number there. (`name` is already an
address, so it needs no `&`.)

**Step 5.** Print the four lines, and refuse a file with no scores (a division by zero would
crash):

```text
    if (count == 0) {
        fprintf(stderr, "report: no scores in %s\n", argv[1]);
        return 1;
    }
    printf("count=%d\n", count);
    printf("total=%d\n", total);
    printf("best=%s %d\n", best_name, best);
    printf("average=%d\n", total / count);
```

`total / count` is a **whole-number** division, so 307 / 4 is 76.

**Step 6.** Write a file of your own with mode `"w"` (it creates the file, or empties it if it
exists):

```text
    FILE *out = fopen("best.txt", "w");
    if (out == NULL) {
        return 1;
    }
    fprintf(out, "%s\n", best_name);
    fclose(out);
    return 0;
```

`fclose` makes sure the buffered data reaches the file. Forgetting it can lose output.

**Step 7.** Build and run:

```text
$ clang -Wall -Wextra -o report report.c
$ ./report scores.txt > result.txt
$ cat result.txt
count=4
total=307
best=alice 90
average=76
$ cat best.txt
alice
$ ./report nope.txt 2> error.txt || true
$ cat error.txt
report: cannot open nope.txt
```

The `|| true` is there because the program rightly exits with status 1 when the file is
missing, and DKSH stops a script on a failing command.

## Your task

1. Complete `report.c` and build `report`.
2. `./report scores.txt > result.txt` (this also creates `best.txt`).
3. `./report nope.txt 2> error.txt || true`

## If something goes wrong

- **`Segmentation fault` right away.** You used the result of `fopen` without checking for `NULL`.
- **`count=5`.** The comment line was counted. Check that you skip lines where `sscanf` does not return 2.
- **`total` is huge or negative.** `total` was not set to 0 before the loop.
- **`best.txt` is empty.** You did not `fclose` it, or wrote before choosing the best.
- **`average=76` but the sum is off.** Check `score` is read as an `int` (`%d`) and added once.
- **`warning: format specifies type`.** The `%d`/`%s` letters must match the types you pass.

## How to know it worked

`report` exists, `result.txt` has four lines, `best.txt` holds `alice` and `error.txt` holds the
one message. Choose Validate my work in the lab menu.

## Further reference

- `man 3 fopen`, `man 3 fgets`, `man 3 sscanf`, `man 3 fprintf`.
