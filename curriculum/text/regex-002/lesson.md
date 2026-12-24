# Regular expressions: the extended kind

## What you will learn

- `+`, `?` and `{n,m}` to say how many times.
- `|` and `( )` to say "this or that" and to group.
- How to reuse a captured part when changing text.

## Before you start

Finish "Regular expressions: the basic kind".

## Words you will meet

- **Extended regular expression** (ERE): the standard style used by `grep -E`,
  `sed -E`, `awk` and Bash `=~`.
- **Group**: part of a pattern inside `( )`, treated as one piece.
- **Capture**: the text a group matched, which `\1`, `\2` can reuse.
- **Alternation**: choosing between patterns with `|`.

## Background

```text
 ([0-9]{1,3}\.){3}
 |            |  |
 group        |  the whole group, three times
              one to three digits, then a real dot
```

Screen-reader description: a group holding one to three digits and a dot,
repeated three times.

| Piece | Meaning |
| --- | --- |
| `+` | one or more of the piece before |
| `?` | zero or one |
| `{3}`, `{1,3}` | exactly 3, or from 1 to 3 |
| `a\|b` | `a` or `b` |
| `( )` | group and capture |
| `[[:digit:]]`, `[[:alpha:]]`, `[[:space:]]` | a digit, a letter, a space |

Everything from the basic lesson (`.`, `*`, `^`, `$`, `[...]`) still works.

## Strengths and weaknesses

**Strengths**

- Much easier to read than the basic style, with no pile of backslashes.
- Standard: `grep -E`, `sed -E` and `awk` understand it on any Unix system.
  (`{n,m}` is missing from a few old `awk` programs.)

**Weaknesses**

- `+ ? | ( ) {` are now special. To search for them as text, add a backslash.
- There is no standard short form such as `\d` for a digit, and no way to say
  "as few as possible" or "only if followed by".
- `\1` in a replacement works in `sed`. Inside a pattern, `-E` does not
  promise it.

## Walkthrough

**Step 1.** Make a practice file:

```console
$ printf 'gd\ngod\ngood\ngoood\nbad\n' > ex.txt
```

**Step 2.** `+` needs at least one `o`:

```console
$ grep -E '^go+d$' ex.txt
god
good
goood
```

**Step 3.** `{2,3}` allows two or three:

```console
$ grep -E '^go{2,3}d$' ex.txt
good
goood
```

**Step 4.** A group with `|` offers a choice:

```console
$ grep -E '^(god|bad)$' ex.txt
god
bad
```

**Step 5.** In `sed -E`, each group is captured. `\1` is the first and `\2` the
second, so you can swap them:

```console
$ echo 'key=value' | sed -E 's/^([a-z]+)=([a-z]+)$/\2=\1/'
value=key
```

## Your task

1. Save the lines of `addresses.txt` that are **only** four groups of one to
   three digits joined by dots in `ips.txt`.
2. Save the lines of `paint.txt` that say `color` or `colour` in `spelled.txt`.
3. Save the lines of `events.log` that **begin** with `WARN` or `ERROR` in
   `alerts.txt`.
4. Turn each `Last, First` in `people.txt` into `First Last` and save it in
   `names.txt`.

Then validate. Each file is compared exactly.

## If something goes wrong

- **`+` or `{3}` is taken as plain text.** You forgot `-E`.
- **`1234.1.1.1` appears.** Add `^` and `$`.
- **`note: WARN ignored` appears.** `^WARN|ERROR` means "`WARN` at the start, or
  `ERROR` anywhere". Group the choice: `^(WARN|ERROR)`.
- **`sed` prints the lines unchanged.** The pattern did not match. Check the
  comma and the space.

## How to know it worked

`ips.txt` has three lines, `spelled.txt` two, `alerts.txt` two and `names.txt`
three.

## Going further

The address pattern checks the shape only: `999.999.999.999` also passes. In
Bash, `[[ $x =~ ^[0-9]+$ ]]` uses this style. DKSH has its own `=~`, which is
closer to the Perl style in the next lesson.
