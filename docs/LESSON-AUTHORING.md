# Lesson authoring guide

Status: working guide for schema v1 and v2. The manifest rules are in
[LESSON-FORMAT.md](LESSON-FORMAT.md); this page covers writing a good lesson.
Examples are `curriculum/fundamentals/terminal-001`, `paths-001` and
`redirection-001`.

## What a lesson contains

| File | Purpose |
| --- | --- |
| lesson.toml | manifest: ids, environment, fixtures, objectives with checks |
| lesson.md | what the learner reads first |
| hints.md | numbered hints, each stronger than the last |
| solution.md | explanation and at least one verified solution; shown only on request |
| fixtures/ | starting files, copied into the workspace |

## lesson.md template (written for a complete beginner)

Assume the reader has never used a terminal. Use these headings in this order;
`tests/content.test.dksh` fails if a required one is missing.

1. **What you will learn**: two or three plain bullets. *(required)*
2. **Before you start**: which lessons to finish first, and what you should
   already be able to do. The first lesson says "no experience needed".
3. **Words you will meet**: every new term with a one-line meaning, before
   it is used. Define by example, not by other jargon. *(required, as
   "Words you will meet")*
4. **Background**: why this matters, with an ASCII diagram and a sentence
   describing it for screen-reader users.
5. **Walkthrough**: numbered steps on a *practice* file whose names differ from
   the task. Show the exact screen in a `console` block (see below), and say
   what each step did, including commands that print nothing. *(required)*
6. **Your task**: numbered steps, then one sentence on how it is checked.
   *(required)*
7. **If something goes wrong**: the mistakes beginners really make, what they
   look like, and how to recover (including reset). *(required)*
8. **How to know it worked**: what the learner should see before validating.
   *(required)*
9. **Going further**: limitations, shell differences, where manuals are.

Style rules:

- Lay code out over several lines: one statement per line, with block bodies
  indented. Do not join statements with `;` to fit a command on one line. To
  create a file, use a `text` block that starts with `cat > FILE` (the checker
  runs it); in a `console` block, further lines of one command start with `> `.
- Say what to type and what you will see. Explain that `$ ` is the prompt and
  is not typed (the first lesson does this; later lessons rely on it).
- One new idea per step. Name keys the first time (Enter, Tab, Ctrl-C).
- Prefer `ls -1` over plain `ls` in transcripts: a screen may print columns,
  while the lab output is one name per line.
- Do not print the answer in lesson.md. Walkthrough files must have different
  names and contents from the task's.
- Keep sentences short. Avoid "simply", "just", "obviously".
- Wording of error messages differs between shells and systems, so show errors
  in `text` blocks and say the wording varies.

## Tested example screens

A fenced block tagged `console` is **executed by the checker**:

````text
```console
$ echo hello
hello
```
````

Each line starting with `$ ` is one command; the lines after it are the exact
output. All blocks in a file run in order in one shell inside a throwaway
bubblewrap workspace built from the lesson's fixtures, once per listed shell, so
`cd` carries over between blocks. Rules:

- One line per command; every command must succeed.
- Output must be identical in Bash and DKSH. Merged stdout and stderr are
  compared.
- Anything that varies (user names, dates, absolute paths, sizes, error text)
  goes in a `text` block, which is **not** checked. Use `cut -c 1-10` to show
  only the permission characters of `ls -l`.
- `solution.md` may use `console` blocks too.

Run `dksh tests/verify-transcripts.dksh [lesson-id ...]`.

## Designing the task

- Test a **result**, not a command. Any valid route must pass.
- Make the result deterministic: fixed fixtures, exact expected text, no
  timestamps, host names, user names, PIDs or sort orders that depend on locale.
- Prefer commands that behave the same in Bash and DKSH. Only list a shell in
  `shells` if the solution was run with it.
- Prefer outputs that cannot vary between GNU, BusyBox and BSD tools
  (`grep -c` over `wc -l`, which some systems pad with spaces).
- Add a decoy that catches the common wrong method (for example a line that
  matches `grep -i` but not `grep`). Then a wrong method fails for a reason the
  hints can explain.
- Tell learners about exact-match rules (trailing newline, case) in the task.

## Checks available in v1

`file_exists`, `file_mode`, `file_contents`. Consequences to design around:

- There is no directory check, so require a file inside the directory.
- There is no "file is absent" check, so a lesson cannot detect `cp` where `mv`
  was intended. Do not write objectives that depend on it.
- There is no check that a command or option was used. Method-specific lessons
  wait for a future schema.

## Hints

Number them from a gentle nudge to nearly the answer. The last hint may name
the command but should not give the full line unless the lesson is an
introduction. Hints never cost XP.

## Verification before merge

1. `dksh --test tests/content.test.dksh` passes (it loads and lints every
   lesson).
2. `dksh tests/verify-transcripts.dksh` passes: every `console` block prints
   exactly what the lesson shows, in each listed shell.
3. Add the lesson's solutions, alternates and at least one wrong attempt to
   `tests/verify-solutions.dksh` and run it. It checks that the starting state
   fails, each solution passes with each listed shell inside a throwaway
   bubblewrap sandbox, and the wrong attempts do not pass.
4. Re-read lesson.md as a beginner would: any answer leakage and any undefined term.
5. Bump `lesson.revision` for any change that alters what a correct solution is.

`tests/verify-solutions.dksh` is a development aid. It does not replace the
product's lab controller or validator tests.

## Content licence

Write lessons from scratch. Do not copy exercises, text or datasets from books,
courses or manual pages. Fixtures are fictional and contain no real
credentials or personal data.
