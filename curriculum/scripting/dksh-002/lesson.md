# Script arguments and options

## What you will learn

- How a script receives the words typed after its name, and how to read them.
- What an **option** is (`-u`, `--prefix TEXT`) and how `cli.parse` reads options for
  you.
- Why a script should refuse options it does not know, and what exit status 2 means.

## Before you start

Finish "Your first DKSH script". You should be able to write a short script, run it
with `dksh`, and check it with `dksh -n`.

## Words you will meet

- **Argument**: any word typed after the script's name.
- **Option** (also called a **flag** or **switch**): an argument that starts with `-`
  and changes how the script behaves. A short option has one dash and one letter
  (`-u`). A long option has two dashes and a word (`--upper`).
- **Option with a value**: an option followed by the text it needs, such as
  `--prefix TEXT` or `--prefix=TEXT`.
- **Positional arguments**: the arguments that are left over once the options are
  taken out. In `shout.dksh -u hello world` they are `hello` and `world`.
- **Exit status**: a number a program leaves behind when it ends. 0 means success.
  A script that is used the wrong way conventionally ends with 2.

## Background

In the last lesson you read the raw list `args`. That works for one argument, but it
gets awkward once a script has options: you would have to look for `-u` anywhere in
the list, take it out, and remember what came after `--prefix`. DKSH has a function
for it, `cli.parse`. You describe the options you want, and it:

- splits the options from the positional arguments;
- converts values to the right type (a whole number, text, or on/off);
- writes the `--help` text for you;
- stops the script with status 2 and a message when someone uses an option wrongly.

```text
dksh shout.dksh -u -p "Log: " disk full
          |
          v   cli.parse({...})
opts.upper  = true
opts.prefix = "Log: "
opts.args   = ["disk", "full"]
```

Screen-reader description: you run the script with some options and words; `cli.parse`
sorts them into a record `opts` where each option is a field and the leftover words
are in a list called `opts.args`.

## Walkthrough

**Step 1.** The raw list again. Words inside quotes stay together as one argument:

```console
$ echo 'print("${args}\n")' > a.dksh
$ dksh a.dksh red 'green apple'
["red", "green apple"]
```

**Step 2.** Ask `cli.parse` to read one on/off option. The first part, in braces,
describes the options. Each has a name, a `type`, a `short` letter, and help text.
The second part gives the script's `about` line for `--help`:

```text
cat > a.dksh <<< 'var o = cli.parse({"loud": {"type": "bool", "short": "l", "help": "shout"}}, {"about": "A demo."})
print("loud=${o.loud} words=${o.args}\n")'
```

```console
$ dksh a.dksh hello there
loud=false words=["hello", "there"]
$ dksh a.dksh -l hello there
loud=true words=["hello", "there"]
```

An option that is not given is `false` for a `bool`. The options can come before or
between the words.

**Step 3.** An option with a value uses `"type": "string"` (text) or `"type": "int"`
(a whole number). `default` is what you get when the option is not given:

```text
cat > a.dksh <<< 'var o = cli.parse({"times": {"type": "int", "short": "n", "default": 1}}, {})
print("${o.times + 1}\n")'
```

```console
$ dksh a.dksh
2
$ dksh a.dksh -n 4
5
$ dksh a.dksh --times=9
10
```

Values are converted for you, so `o.times + 1` is arithmetic, not text.

**Step 4.** `--help` and `-h` come for free. The script's own name appears in the
text, so the exact output depends on the file name. This sample is shown, not run:

```text
$ dksh a.dksh --help
Usage: a.dksh [options] [args...]

A demo.

Options:
  -n, --times NUMBER  (default: 1)
  -h, --help          show this help and exit
  -d, --debug         turn on debug output
```

**Step 5.** Wrong use is refused, and the script's status is 2. The exact wording of
the message belongs to DKSH, so this is shown, not run:

```text
$ dksh a.dksh --bogus
a.dksh: unknown option --bogus
Try 'a.dksh --help' for more information.
```

The status is not shown on screen. `status(COMMAND)` runs a command and gives you its
exit status without stopping. Here `2> /dev/null` hides the message (standard error)
so that only the number shows:

```console
$ echo 'var o = cli.parse({"loud": {"type": "bool", "short": "l"}}, {})' > a.dksh
$ print("${status(dksh a.dksh --bogus 2> /dev/null)}\n")
2
$ print("${status(dksh a.dksh -l)}\n")
0
```

Messages go to *standard error*, a separate stream from the normal output, so a
script that refuses its options prints nothing on standard output.

**Step 6.** A lone `--` means "no more options": everything after it is a positional
argument even if it starts with a dash. Use it for a word like `-u` that you want to
treat as plain text:

```text
cat > a.dksh <<< 'var o = cli.parse({"upper": {"type": "bool", "short": "u"}}, {})
print("${o.args}\n")'
```

```console
$ dksh a.dksh -- -u
["-u"]
```

## Your task

Write `shout.dksh` in the lab's top folder. It must:

1. Print all its positional words on **one line**, separated by single spaces, ending
   with a line break. `dksh shout.dksh hello world` prints `hello world`.
2. Accept `--upper` or `-u`, a switch that prints the words in capital letters:
   `HELLO WORLD`.
3. Accept `--prefix TEXT` or `-p TEXT` (and `--prefix=TEXT`). The text is printed
   *in front of* the words, exactly as given. `--upper` must not change the prefix:
   `dksh shout.dksh -u -p 'Log: ' disk full` prints `Log: DISK FULL`.
4. Stop with exit status 2 and print nothing on standard output when given an option
   it does not know (`--bogus`) or `-p` with no value. `cli.parse` does this for you
   as long as you describe your options in it.

Two helpers you will need: `text.join(list, separator)` makes one string from a list,
and `text.upper(string)` changes the letters to capitals. Try the script yourself
with several argument combinations before you validate. The trainer checks the
syntax, then runs the script with a set of arguments and compares the output and exit
status exactly.

## If something goes wrong

- **"unknown option" for an option you do want.** It is missing from the options
  you passed to `cli.parse`, or the name has a typo.
- **`-u` shows up in the output.** `cli.parse` was given the option description but
  the script still prints `args` instead of `opts.args`.
- **A word that looks like `["hello", "world"]` with brackets and quotes.** You
  printed the list. Make one string with `text.join(opts.args, " ")`.
- **"fn has no members".** Functions take the value first: `text.upper(line)`, not
  `line.upper()`.
- **The prefix is shouted too.** Capitalise the words first, then add the prefix.
- **Your script has several lines and `echo` is awkward.** Use an editor (`nano
  shout.dksh`) or the multi-line form shown in the hints.

## How to know it worked

`dksh shout.dksh -u -p 'Log: ' disk full` prints `Log: DISK FULL`,
`dksh shout.dksh --bogus` prints only an error message (on standard error), and
`dksh -n shout.dksh` prints nothing.

## Going further

`dksh shout.dksh --help` shows the help `cli.parse` wrote. The `help` text of each
option appears there, so write it for the person who will read it. Every script that
calls `cli.parse` also accepts `--debug`. Bash scripts read options with a different
tool (`getopts`); the Bash lessons teach that separately.
