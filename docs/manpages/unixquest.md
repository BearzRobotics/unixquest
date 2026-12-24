# NAME
unixquest(1) — learn Unix and Linux with real commands in disposable labs

Status: **in development.** Implemented: the menu with practice labs,
`list`, `progress`, `validate-content`, `doctor`, `--help` and `--version`.
`lesson` is *not implemented*. Practice labs need Linux and bubblewrap; see
SECURITY and BUGS for the limits of this first version.

# SYNOPSIS
**unixquest** [**--content** *DIR*]

**unixquest list** [**--path** *ID*] [**--content** *DIR*]

**unixquest progress** [**--content** *DIR*]

**unixquest** [**-h** | **--help** | **--version**]

**unixquest validate-content** [**--**] *PATH*

**unixquest validate-content** **-h** | **--help**

# DESCRIPTION
unixquest is a Unix and Linux trainer. With no command it opens a menu where
you can follow learning paths, read lessons, ask for hints one at a time, see
solutions (after a confirmation), practise in a disposable lab, and view or
erase your progress. In a practice lab you are given a real `bash` or `dksh`
shell in a sandbox with a few starting files; type `exit` (or Ctrl-D) to come
back, then choose "Validate my work". In this version **Ctrl-C also leaves the
lab shell** and returns to the menu (your files are kept; open the shell again),
and there is no job control (`fg`, `bg`, Ctrl-Z). If the sandbox cannot be made
safe, the menu says why and starts nothing. The menu works on a terminal and falls back to numbered lines when input
is piped, over ssh, or with `TERM=dumb`. Menu items that are not built yet are
labelled "not available yet".

Requires dksh 0.16.0-alpha.5 (the only version tested). The launcher is written
in dksh and run as `bin/unixquest` from a checkout. There is no installer.

# OPTIONS
**-h**, **--help**
: Print usage and exit with status 0. It never reads lesson files or does other
work. It must be the only argument, or follow `validate-content`. In any other
position with extra arguments it is a usage error.

**--version**
: Print `unixquest VERSION` (currently `0.4.0`) and exit 0. It must be the
only argument.

**--content** *DIR*
: Use the lessons under *DIR* instead of the built-in ones (the `curriculum`
directory next to the program). Applies to the menu, `list` and `progress`.

**--path** *ID*
: With `list`, show only the learning path with this id.

**--**
: With `validate-content`, end the options, so a *PATH* that starts with a dash
can be given.

# COMMANDS
**validate-content** *PATH*
: Check lesson packs against schema version 1 (see docs/LESSON-FORMAT.md).
*PATH* is one lesson directory (it contains `lesson.toml`), or a folder holding
lessons directly or one level down, as in `curriculum/fundamentals/paths-001`.
There is no default for *PATH*; it is required, and exactly one is accepted.

: For each lesson it checks the manifest (fields, types, ids, modes, paths,
objectives), that `lesson.md`, `hints.md` and `solution.md` exist and are valid
UTF-8 within size limits, and that each fixture source is a regular file under
`fixtures/` (not a link). When *PATH* holds several lessons it also checks
the set for duplicate lesson ids, unknown prerequisites and prerequisite
cycles. A single lesson directory is checked alone: its prerequisites are not
resolved against other lessons.

: It reads files only. It does not run lessons, fixtures, setup or validation
code, and it does not start a lab.

**list**
: Prints one line per lesson in learning-path order: status (`new`, `review`
or `completed`), id, XP and title. `review` means the lesson changed after you
completed it; practising it again awards no second XP. Reads your progress
file but never changes it.

**progress**
: Prints your XP, your rank (Apprentice up to Unix Master), how many lessons you completed, the achievements you have earned or can still earn, and each lesson's status. Rank and achievements are worked out from your progress each time; they are not stored and give no extra XP.

**(no command)**
: Opens the menu. In every menu the Escape key goes back one screen, and in the
home menu it quits, as do choosing Quit and end of input (status 0). In a practice
lab the first Escape asks "Leave the lab?" and a second Escape leaves, because the
files in a lab are discarded; choose "Stay in the lab" to keep working. The lesson
reader closes with `q` or Escape.
Progress is saved only after every objective of a lesson passes. XP is awarded
once per lesson. Erasing progress needs a confirmation and keeps the old file as
a backup.
On a colour terminal at least 70 columns wide the menu has a page beside it. In
windows of 15 rows or more, a status box under the menu of the home, path,
lesson and progress screens shows your rank, XP and awards, and what the
highlighted lesson or path would add.

**doctor**
: Checks this computer for what practice labs need and prints one line per
item, tagged `[ok]`, `[MISSING]` or `[note]`, then what to do about anything
missing. It changes nothing. The only thing it starts is the sandbox
self-test (a throwaway sandbox that must not see a canary file in a temporary
folder). Exit status 0 when everything required is present, 3 when something
required is missing, 2 for extra arguments.

**lesson**
: Not implemented. It prints a message on standard error and exits 3.

# EXAMPLES
Check the whole shipped curriculum (output from this repository):

```text
$ unixquest validate-content curriculum
ok    fundamentals/find-001 (find-001)
...
ok    text/textools-001 (textools-001)
11 lessons checked, 0 invalid
```

A lesson with a problem:

```text
$ unixquest validate-content ./my-lesson
FAIL  my-lesson
        hints.md: missing or not a regular file
1 lesson checked, 1 invalid
```

Check a single lesson directory, then use the status in a script:

```sh
unixquest validate-content curriculum/fundamentals/paths-001 && echo valid
```

The example outputs above come from real runs of this version; the counts and
lesson list change as lessons are added.

# EXIT STATUS
| Status | Meaning | What to do |
| --- | --- | --- |
| 0 | every lesson is valid, or help or version was shown | nothing |
| 1 | `validate-content`: a lesson or the set is invalid, or *PATH* is missing or has no lesson. `list`, `progress`: unknown path id, or the progress file cannot be read (it is never overwritten) | read the message; for progress, fix or move the file named in it |
| 2 | wrong usage: unknown option or command, missing or extra *PATH* | read the message and `unixquest --help` |
| 3 | a requirement or feature is unavailable: no lessons found under the content directory, or a command that is not implemented | check `--content`, or see the status line at the top of this page |

# ENVIRONMENT
`XDG_DATA_HOME`
: Where progress is kept: `$XDG_DATA_HOME/unixquest`. A relative value is
ignored. If unset, `~/.local/share/unixquest`.

`HOME`
: Used when `XDG_DATA_HOME` is not usable. If neither gives an absolute path,
`list`, `progress` and the menu exit 1.

`XDG_STATE_HOME`
: Where practice labs live while they exist: `$XDG_STATE_HOME/unixquest/labs`
(default `~/.local/state/unixquest/labs`). A relative value is ignored.

`TERM`, `NO_COLOR`
: Read by dksh's terminal toolkit, which picks full screen or plain lines. The
lab shell receives `TERM` only if it is a plain terminal name, otherwise `dumb`.
Nothing else from your environment reaches the lab.

# FILES
`validate-content` reads `lesson.toml`, `lesson.md`, `hints.md`, `solution.md`
and `fixtures/` in each lesson directory, and `paths.toml` at the root of a set,
and writes nothing.

`$XDG_DATA_HOME/unixquest/progress.json`
: Your progress: schema 1, JSON, mode 0600 in a 0700 directory. Per lesson id it
holds the completed revision, timestamps, XP awarded and which objectives
passed. No commands you typed are recorded. It is written atomically under the
lock directory `progress.lock`. `progress.json.bak-STAMP` appears after
"Erase all progress".

`paths.toml`
: Optional learning-path order at the content root; see docs/LESSON-FORMAT.md.

# DIAGNOSTICS
Each problem is one line, `where: message`, indented under its lesson, for
example ``lesson: unknown field `surprise` `` or `fixtures[0].mode: must be a
four-digit octal string ...`. Text taken from lesson files is shown with control
characters, including escape sequences, replaced by `\xNN`, and text that is
not valid UTF-8 is replaced by a placeholder. Messages for usage errors and a
missing *PATH* go to standard error.

# SECURITY
Commands you type in a practice lab run only inside a bubblewrap sandbox: no
network, no access to your files or home folder, an empty environment, nested
user namespaces blocked, and limits on memory (2 GiB), file size (64 MiB), CPU
time (1 hour) and total time (4 hours). Only the lab folder is writable. The
program checks these protections the first time you open a lab and refuses to
start, with the reason, if any is missing or if it is run as root; it never
falls back to running on your system (docs/BACKEND-CONTRACT.md,
docs/BACKEND-BWRAP.md). Your work is checked by a trusted script that runs in a
second read-only sandbox, never by reading the lab from your system. Leftover
labs from a crash are removed the next time the menu starts.

The lab can start at most about 512 more processes than you already have
running. Lessons that are not the built-in curriculum ask for confirmation
before a lab shell opens. Known gaps: the shell's output goes
straight to your terminal without filtering, so a lesson file that holds
terminal control codes could affect your terminal (use only lessons you trust;
the built-in ones are plain text); and tests could not prove that `--new-session`
alone stops keystroke injection (TIOCSTI) on kernels where it is enabled. Lesson text shown in the menu has control
characters and escape sequences made visible. The progress file is data only and
is never executed. A progress file from a newer version, or one that is
damaged, is reported and left untouched.

Lesson files are treated as untrusted data. The command parses and validates
them and never executes anything from them, so it needs no sandbox and no
privileges. At most 5000 lessons are read from one *PATH*. It rejects fixtures
that are links or special files. Symbolic links to directories under *PATH* are
not followed when looking for lessons.

# COMPATIBILITY
Tested only on Linux with dksh 0.16.0-alpha.5. Stale-lock detection for the
progress file uses /proc (Linux only). Other dksh versions and other
operating systems are untested. Output uses plain text with no colour, so it
works in a pipe and in `TERM=dumb`.

# SEE ALSO
docs/LESSON-FORMAT.md, docs/LESSON-AUTHORING.md, docs/SANDBOX-SECURITY.md,
docs/DKSH-COMPATIBILITY.md, ai/SPECS.md.

# AUTHORS
Project contributors.

# LICENSE
GPL-2.0-only.
