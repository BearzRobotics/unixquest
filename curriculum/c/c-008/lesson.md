# Strings: arrays of characters

## What you will learn

- That C has no string type: a **string** is an array of `char` ending in a zero byte.
- How `'\0'`, the **terminator**, marks the end, and why forgetting it causes bugs.
- How to walk a string, copy it, change it in place, and reverse it.
- The difference between a string **literal** (read-only) and an array you can change.
- Why copying needs room: **buffer overflow**.

## Before you start

Finish "Pointers and arrays". A `char *` is a pointer to the first character.

## Words you will meet

- **`char`**: a small integer that holds one character. `'A'` is 65 in ASCII.
- **String**: characters one after another, then a byte with value 0.
- **Terminator** (`'\0'`, the "null character"): the zero byte that ends a string. It is not
  the same as the digit `'0'` (which is 48) nor the pointer `NULL`.
- **ASCII**: the table that gives each character a number. `'a'` is 97 and `'A'` is 65, so
  a capital is 32 less than the matching lower-case letter.
- **String literal**: text written in quotes in the source, such as `"hello"`. It is stored
  in read-only memory: do not change it.
- **Buffer**: an array that holds data. **Buffer overflow**: writing beyond its end.
- **In place**: changing the original instead of making a new copy.

## Background

`char word[32] = "unixquest";` makes 32 bytes. Nine hold the letters, one holds `'\0'`, the
rest are zero:

```text
   index:   0   1   2   3   4   5   6   7   8   9   10 ...  31
          +---+---+---+---+---+---+---+---+---+----+----+     +----+
   word:  | u | n | i | x | q | u | e | s | t | \0 | \0 | ... | \0 |
          +---+---+---+---+---+---+---+---+---+----+----+     +----+
            ^                                   ^
            word, a pointer to the first        the terminator: "the string ends here"

   as numbers: 117 110 105 120 113 117 101 115 116   0
```

The length of a string is how far you can go before reaching `'\0'`. There is no stored
length: every function that needs one has to count. That is why `str_length("")` is 0: the
very first byte is already the terminator.

Reversing in place walks two markers toward each other and swaps:

```text
   u n i x q u e s t        i=0 j=8   swap u,t
   t n i x q u e s u        i=1 j=7   swap n,s
   t s i x q u e n u        i=2 j=6   swap i,e
   t s e x q u i n u        i=3 j=5   swap x,u
   t s e u q x i n u        i=4 j=4   stop (i < j is false)
   result: tseuqxinu   (the middle letter q stays in the middle)
```

Copying needs a destination at least as long as the source **plus one** for the terminator.
Writing more than the destination holds corrupts whatever is next in memory.

## Walkthrough

**Step 1.** Read `mystr.h` and `main.c`. `main` uses each function and prints the result.

**Step 2.** Build the unfinished program:

```console
$ clang -Wall -Wextra -o mystr main.c mystr.c
$ ./mystr
length=0
empty=0
copy=
reversed=
original=unixquest
upper=unixquest
mixed=a-b_c 9z
```

**Step 3.** `str_length`: count until the terminator.

```text
int str_length(const char *s)
{
    int n = 0;
    while (s[n] != '\0') {
        n++;
    }
    return n;
}
```

**Step 4.** `str_copy`: copy each character, then write the terminator yourself.

```text
void str_copy(char *dst, const char *src)
{
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}
```

**Step 5.** `str_reverse`: two indexes, `i` from the start and `j` from the last character.

```text
void str_reverse(char *s)
{
    int i = 0;
    int j = str_length(s) - 1;
    while (i < j) {
        char tmp = s[i];
        s[i] = s[j];
        s[j] = tmp;
        i++;
        j--;
    }
}
```

**Step 6.** `str_upper`: characters are numbers, so arithmetic works. `'a' - 'A'` is 32.

```text
void str_upper(char *s)
{
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = s[i] - ('a' - 'A');
        }
    }
}
```

Only letters between `a` and `z` change; `-`, `_`, space and digits are left alone.

**Step 7.** Build, run, save:

```text
$ clang -Wall -Wextra -o mystr main.c mystr.c
$ ./mystr
length=9
empty=0
copy=unixquest
reversed=tseuqxinu
original=unixquest
upper=UNIXQUEST
mixed=A-B_C 9Z
$ ./mystr > result.txt
```

Note that `original` is still lower-case when printed: reversing changed the **copy**.

## Your task

1. Complete the four TODO functions in `mystr.c`.
2. Build with `clang -Wall -Wextra` into `mystr`.
3. Run it and save the output in `result.txt`.

## If something goes wrong

- **Garbage after the copy (`copy=unixquest@#$`).** You did not write the final `'\0'`.
- **`reversed=` is empty, or the string is lost.** The terminator moved. Swap only the letters.
- **`str_upper` changes `-` or digits.** Your test is wrong: check `>= 'a' && <= 'z'`.
- **`Segmentation fault`.** Writing to a string literal (`char *s = "abc"; s[0] = 'x';`) or off the end.
- **`str_length` is off by one.** Do not count the terminator.

## How to know it worked

`mystr` exists and `result.txt` holds the seven lines above. Choose Validate my work in the
lab menu.

## Further reference

- `man 3 strlen`, `man 3 strcpy`, `man 3 toupper`: the standard library has all of these.
  Writing them yourself once shows what they do. In real programs use the library versions.
