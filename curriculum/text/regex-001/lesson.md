# Regular expressions: the basic kind

## What you will learn

- How to describe the shape of a line, not only a word in it.
- The symbols `.`, `*`, `^`, `$` and `[...]`.
- What the basic style is good at, and where it gets awkward.

## Before you start

Finish "Search inside files". You should know `grep` and `>`.

## Words you will meet

- **Regular expression** (regex): a pattern that describes text.
- **Anchor**: a symbol that ties a pattern to the start (`^`) or end (`$`) of a
  line.
- **Character class**: a list in `[...]` that matches any one character in it.
- **Basic regular expression** (BRE): the oldest standard style, used by plain
  `grep` and `sed`.

## Background

A regex is read from left to right, one piece at a time.

```text
 ^      [A-Z]          [0-9]*        $
 |        |               |          |
 start    one capital     any number  end
                          of digits
```

Screen-reader description: start of line, then one capital letter, then zero or
more digits, then end of line.

| Piece | Meaning |
| --- | --- |
| `.` | any one character |
| `*` | the piece before it, zero or more times |
| `^` | start of the line |
| `$` | end of the line |
| `[abc]`, `[a-z]` | one character from the list or range |
| `[^abc]` | one character that is not in the list |
| `\.` | a real dot |

Put a pattern in single quotes. The shell then passes it on unchanged.

## Strengths and weaknesses

There are three styles of regex: basic (this lesson), extended (the next one)
and Perl (the one after).

**Strengths of the basic style**

- It works with `grep` and `sed` on any Unix system.
- `+`, `?`, `|`, `(` and `{` are ordinary characters, which is handy when you
  search program code.

**Weaknesses**

- Repeating or grouping needs backslashes, such as `\{2\}` and `\(ab\)`, which
  are hard to read.
- The standard has no "one or more" or "or". You write `aa*` for one or more
  `a`. GNU tools add `\+` and `\|`, but other systems may not.

## Walkthrough

**Step 1.** Make a practice file:

```console
$ printf 'cat\ncart\nct\nbobcat\nc.t\ncat food\n' > words.txt
```

**Step 2.** A dot matches any one character, including a real dot:

```console
$ grep 'c.t' words.txt
cat
bobcat
c.t
cat food
```

**Step 3.** `^` and `$` mean the whole line must fit:

```console
$ grep '^c.t$' words.txt
cat
c.t
```

**Step 4.** `\.` means only a real dot:

```console
$ grep 'c\.t' words.txt
c.t
```

**Step 5.** `*` repeats the piece before it, here `r`, zero or more times:

```console
$ grep '^car*t$' words.txt
cat
cart
```

**Step 6.** `sed` changes text. `s/PATTERN/NEW/g` replaces every match with
`NEW`. Here each run of `o` becomes one `0`:

```console
$ printf 'foo boooo\n' | sed 's/oo*/0/g'
f0 b0
```

## Your task

1. Save the lines of `server.log` that **begin** with `ERROR` in `errors.txt`.
2. Save the names in `files.txt` that **end** in `.conf`, with a real dot, in
   `configs.txt`.
3. Save the lines of `codes.txt` that are exactly two capital letters followed
   by one digit in `valid.txt`.
4. Use `sed` to turn every run of spaces in `spaced.txt` into one space, and
   save the result in `clean.txt`.

Then validate. Each file is compared exactly.

## If something goes wrong

- **Too many lines match.** Add `^` at the start, `$` at the end, or both.
- **`readme-conf` is in your answer.** A plain dot matches any character. Write
  `\.`.
- **Every space vanished or doubled.** To mean "one or more spaces", write two
  spaces and then `*`.
- **Nothing matches.** Check the quotes and the capital letters. Reset the lab
  if a fixture file was overwritten.

## How to know it worked

`errors.txt` has two lines, `configs.txt` two, `valid.txt` three, and
`cat clean.txt` shows single spaces.

## Going further

`man 7 regex` describes the standard styles where it is installed. A shell
pattern such as `*.conf` is not a regex: there `*` means "any text".
