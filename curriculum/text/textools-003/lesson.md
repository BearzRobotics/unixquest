# Find and replace with sed

## What you will learn

- What `sed` is: a **stream editor** that changes text as it flows past, without opening an
  editor.
- The substitute command `s/old/new/`, and the `g` flag that changes every match on a line.
- How to delete lines (`/pattern/d`) and print only some lines (`-n 2,3p`).
- How to edit a file in place with `sed -i`, and why to try it on a copy first.

## Before you start

Finish "Sort, unique and count". You should be comfortable with `>`, `|` and `cat`.
This lesson uses GNU `sed` (the one on most Linux systems) and BusyBox `sed`. The macOS
and BSD `sed` differ in `-i`; see "Going further".

## Words you will meet

- **Stream editor**: a program that reads text, changes it by rules and writes the result,
  line by line, leaving the original alone unless you ask otherwise.
- **Pattern**: the text to look for, such as `cat`.
- **Substitute**: replace the text a pattern matches.
- **Flag**: a letter after the command that changes how it works. `g` means "global".
- **In place**: changing the file itself rather than printing a changed copy.
- **Address**: which lines a command applies to: a line number, a range `2,3`, or a
  pattern between slashes `/dog/`.

## Background

`sed` reads input line by line, applies the commands you give, and prints the result:

```text
story.txt  -->  sed 's/cat/fox/'  -->  screen (or a file with >)
(unchanged)
```

Screen-reader description: the file goes into `sed`, `sed` swaps text according to the
command, and the changed lines come out on the screen. The file on disk stays the same
unless you redirect the output or use `-i`.

The commands in this lesson:

| Command | Does |
|---|---|
| `s/old/new/` | in each line, replace the **first** `old` with `new` |
| `s/old/new/g` | replace **every** `old` in each line |
| `/pattern/d` | delete lines that match the pattern |
| `-n '2,3p'` | `-n` means print nothing by default; `2,3p` prints lines 2 to 3 |
| `-i` | edit the file itself (GNU and BusyBox sed) |

Put the command in single quotes so that the shell leaves `/`, `$` and `*` alone.

## Walkthrough

The lab has `story.txt` with three lines. Use `cat story.txt` to see it.

**Step 1.** Replace the first match on each line. Line 2 has two cats, and only the first changes:

```console
$ sed 's/cat/fox/' story.txt
The fox sat on the mat.
The fox saw a cat.
A dog saw the fox.
```

**Step 2.** The `g` flag changes every match on a line:

```console
$ sed 's/cat/fox/g' story.txt
The fox sat on the mat.
The fox saw a fox.
A dog saw the fox.
```

**Step 3.** `sed` printed the changed text, and `story.txt` is still as it was. To keep the
result, redirect it into a new file:

```console
$ sed 's/mat/rug/' story.txt > changed.txt
$ cat changed.txt
The cat sat on the rug.
The cat saw a cat.
A dog saw the cat.
$ head -n 1 story.txt
The cat sat on the mat.
```

**Step 4.** Delete the lines that match a pattern:

```console
$ sed '/dog/d' story.txt
The cat sat on the mat.
The cat saw a cat.
```

**Step 5.** Print only some lines. `-n` turns off the normal printing, and `p` prints the lines
you choose. `2,3p` means lines 2 to 3, and `$p` the last line:

```console
$ sed -n 2,3p story.txt
The cat saw a cat.
A dog saw the cat.
$ sed -n '$p' story.txt
A dog saw the cat.
```

**Step 6.** Edit in place with `-i`. Practise on a copy: nothing can be undone afterwards.

```console
$ cp story.txt practice.txt
$ sed -i 's/dog/hen/' practice.txt
$ cat practice.txt
The cat sat on the mat.
The cat saw a cat.
A hen saw the cat.
```

**Step 7.** Several commands in one run: join them with `;`, or give each its own `-e`:

```console
$ sed -e 's/cat/fox/g' -e 's/dog/hen/' story.txt
The fox sat on the mat.
The fox saw a fox.
A hen saw the fox.
```

**Step 8.** Another separator. If the text has slashes, `s` accepts any character after
the `s`, so the pieces need no escaping:

```console
$ echo "/usr/bin/sed" | sed 's|/usr|/opt|'
/opt/bin/sed
```

## Your task

Using `story.txt`, create these files with `sed`. Each is exactly the output of one
`sed` command, and nothing is typed by hand.

1. `first.txt`: `story.txt` with the **first** `cat` on each line changed to `fox`.
2. `all.txt`: `story.txt` with **every** `cat` changed to `fox`.
3. `nodog.txt`: `story.txt` without the lines that mention a dog.
4. `middle.txt`: only lines 2 and 3 of `story.txt`.
5. `edit.txt`: a copy of `story.txt` in which `mat` was changed to `rug` **in place** with
   `sed -i`.

`story.txt` itself must stay as it was. Check each file with `cat` before you validate.

## If something goes wrong

- **`sed: -e expression #1, char N: ...`.** A quote or a slash is missing. The command
  needs the form `s/old/new/`, with all three slashes.
- **The file is empty.** `sed -i` or `>` on the *same* file you are reading empties it
  (`sed ... story.txt > story.txt` destroys it). Write to a different file, or use `-i`.
- **`story.txt` changed.** You used `-i` on it. The lab can be reset, and completed
  lessons are kept.
- **Only the first match changed.** Add `g`: `s/cat/fox/g`.
- **Nothing printed with `-n`.** `-n` needs a `p` command to say what to print.
- **On macOS or BSD, `-i` complains.** Their `sed` wants `-i ''`. This lab uses GNU or
  BusyBox `sed`.

## How to know it worked

`cat all.txt` shows `The fox sat on the mat.`, `The fox saw a fox.` and `A dog saw the fox.`;
`cat story.txt` still has `cat` in all three lines.

## Going further

`sed -E` turns on extended patterns such as `(cat|dog)` and `+`. `s/old/new/2` changes only
the second match, `y/abc/xyz/` swaps single letters (like `tr`), and `sed '1d'` deletes the
first line. For anything longer, a script in Bash or DKSH is easier to read. DKSH also has
`text.replace(text, from, to)` for the same job on a string. Regular expressions have
their own lessons later in the curriculum.
