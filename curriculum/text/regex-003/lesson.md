# Regular expressions: the Perl kind

## What you will learn

- Short forms: `\d`, `\w`, `\s` and `\b`.
- Taking as few characters as possible with `*?`.
- Matching only when something follows, and finding repeated words.

## Before you start

Finish "Regular expressions: the extended kind".

## Words you will meet

- **Perl-style regex**: the richer style that came from the Perl language.
  Python, JavaScript and many others use something close to it.
- **Word boundary**: the edge between a word and what is not a word, `\b`.
- **Lazy**: taking as little text as possible. The usual way, **greedy**, takes
  as much as possible.
- **Lookahead**: a check for what comes next, without including it.
- **Backreference**: `\1` inside a pattern, meaning "that same text again".

## Background

```text
 text:      "ada" role="admin"
 ".*"       ^^^^^^^^^^^^^^^^^^   greedy: first quote to last quote
 ".*?"      ^^^^^                lazy: first quote to the next one
```

Screen-reader description: the greedy pattern covers the whole text, the lazy
one stops at the second quote mark.

| Piece | Meaning |
| --- | --- |
| `\d` `\w` `\s` | a digit, a word character (letter, digit, `_`), a space |
| `\b` | word boundary |
| `*?` `+?` | lazy repeat |
| `(?=x)` | only if `x` comes next |
| `(?!x)` | only if `x` does not come next |
| `\1` | the text of group 1 again |

You do not need the Perl language for this. `grep -P` reads Perl-style
patterns. Add `-o` to print only the part that matched, not the whole line.
`\K` means "match what came before, but leave it out of the result".

## Strengths and weaknesses

| Style | Strengths | Weaknesses |
| --- | --- | --- |
| Basic | works everywhere; `+ ( \|` are plain text | backslashes; no standard "one or more" or "or" |
| Extended | readable; standard in `grep -E`, `sed -E`, `awk` | no `\d`, lazy repeat or lookahead |
| Perl | short forms, lazy repeat, lookahead, backreferences | not in `sed` or `awk`; `grep -P` is a GNU extra; some patterns are very slow |

Use the simplest style that does the job: it works in more places.

**A warning about speed.** A Perl-style engine tries one choice after another.
A pattern such as `(a+)+$` on a long line that does not match can take a very
long time, or make the program give up with an error. Do not run patterns from
people you do not trust.

"Perl-style" differs from tool to tool. Many languages use something close to
it. DKSH's `regex` knows `\d`, `\b` and `*?`, but has no lookahead or
backreferences; in exchange it is never very slow. It can also change text,
which `grep` cannot:

```text
var date = regex('(\d+)/(\d+)')
print(date.replace("31/12", '$2-$1'))     # prints 12-31
```

## Walkthrough

**Step 1.** Make a practice file:

```console
$ printf 'id 42 ok\nid x7 bad\ntag <a> <b>\n' > demo.txt
```

**Step 2.** `\d+` is one or more digits, and `\b` keeps `x7` out:

```console
$ grep -P '\b\d+\b' demo.txt
id 42 ok
```

**Step 3.** `-o` prints only the match, and `\K` drops the `id ` before it:

```console
$ grep -oP 'id \K\w+' demo.txt
42
x7
```

**Step 4.** Greedy takes as much as it can, lazy as little:

```console
$ grep -oP '<.*>' demo.txt
<a> <b>
$ grep -oP '<.*?>' demo.txt
<a>
<b>
```

**Step 5.** `(?=%)` requires a `%` next but does not include it:

```console
$ echo '5% of 80, then 10%' | grep -oP '\d+(?=%)'
5
10
```

**Step 6.** `\1` matches the same text again, here a doubled letter:

```console
$ printf 'book\nbark\n' | grep -P '(\w)\1'
book
```

## Your task

1. Save the lines of `animals.txt` with `cat` as a whole word in `cats.txt`.
2. Save the first quoted value of each line of `users.txt`, without the quotes,
   in `first.txt`.
3. Save each number in `prices.txt` that is followed by ` USD`, one per line,
   in `usd.txt`.
4. Save the lines of `draft.txt` that have the same word twice in a row in
   `doubled.txt`.

Then validate. Each file is compared exactly.

## If something goes wrong

- **`first.txt` holds most of the line.** Your pattern is greedy. Use `.*?`.
- **`concatenate` appears.** Put `\b` on both sides of `cat`.
- **`this is fine` appears in `doubled.txt`.** The `is` inside `this` matched.
  Put `\b` before the group and after `\1`.
- **Whole lines come out when you wanted only a part.** Add `-o`.
- **`grep` says `-P` is not supported.** That `grep` was built without it, or is
  not GNU `grep`.

## How to know it worked

`cats.txt` has two lines, `first.txt` two, `usd.txt` three and `doubled.txt`
two.

## Going further

`man grep` describes `-P`, and `man pcre2pattern` every feature, where those
manuals are installed.
