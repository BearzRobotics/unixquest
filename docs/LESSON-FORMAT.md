# Lesson pack format, schema versions 1, 2 and 3

A lesson is a directory with lesson.toml, lesson.md, hints.md, solution.md and
optional fixtures/. Treat Markdown as untrusted display content; no executable
HTML, remote assets, or embedded shell actions. Lesson texts are UTF-8.

Manifest is TOML. Required keys are shown in the bundled permissions-001
example. Reject unknown schema versions, fields or enums rather than guessing.
Validate types, bounded sizes, duplicate IDs, dependency references and cycles.
IDs are stable lowercase ASCII slugs matching [a-z0-9]+(-[a-z0-9]+)*;
revision is a positive integer. Paths are relative to the lab root, normalized,
and cannot escape it. Pack paths always use slash separators. No absolute paths,
empty components, dot or dot-dot segments, links or special files.

## Manifest fields

| Section / field | Type and semantics |
| --- | --- |
| schema_version | integer, 1, 2 or 3. Version 2 is needed for the four checks and the `directories` table marked "(v2)" below, version 3 for the script checks marked "3". A manifest that uses a feature of a newer version is rejected. A reader accepts all three |
| lesson.id, title, category | nonempty strings; unique stable lesson ID |
| lesson.revision | positive integer; increment for substantive exercise changes |
| lesson.difficulty | integer 1–5 |
| lesson.xp | nonnegative integer awarded once per lesson ID |
| lesson.estimated_minutes | positive integer; recommendation, never time limit |
| lesson.shells | nonempty list containing bash and/or dksh; availability probed |
| lesson.prerequisites | list of existing lesson IDs, or empty |
| environment.backend | bubblewrap in v1; future enum additions versioned |
| environment.profile | runtime profile ID, resolved against trusted catalog |
| environment.network | boolean; must be false for v1 |
| environment.root | boolean; must be false for v1 |
| environment.requires | optional list (at most 8) of plain program names the lab needs, such as `["clang", "awk"]`; each matches `^[a-z][a-z0-9_+-]{0,31}$`. Additive: no schema version bump. If one is missing from the host, unixquest says which package to install and does not start the lab; it never installs anything. Checked in `src/content.dksh`, looked up by `src/tools.dksh` |
| fixtures | optional array of source, path, mode tables |
| directories | (v2) optional array of path, mode tables: empty starting folders |
| objectives | nonempty array of objective tables |

Fixture source is a regular file beneath fixtures/; path is destination relative
to the learner's workspace. Mode is a four-digit octal string such as "0644"
(permission bits only; no setuid/setgid/sticky in v1). The controller creates
parent directories safely and must reject conflicting destination paths.

Each objective contains unique id (slug), description (text), and check
(an inline table). Check types:

| check.type | Schema | Required fields | Success |
| --- | --- | --- | --- |
| file_exists | 1 | path | regular file exists (not a symlink) |
| file_mode | 1 | path, mode | regular file permission bits exactly match mode |
| file_contents | 1 | path, text | exact UTF-8 bytes equal text including newlines |
| dir_exists | 2 | path | a real folder is at path (a link to a folder does not count) |
| dir_mode | 2 | path, mode | a real folder whose permission bits exactly match mode |
| file_absent | 2 | path | nothing at all exists at path; a file, folder, link (even a dangling one) or special file means fail. If the inspection fails the result is `error`, never `pass` |
| symlink_target | 2 | path, target | path is a symbolic link whose stored text equals target. `target` must be a safe relative path (no leading `/`, no `.` or `..` part, at most 255 characters). The link is never followed or opened, and its text is never shown to the learner |

| script_syntax | 3 | path, shell | a regular file that `bash -n` or `dksh -n` accepts, run in a throwaway sandbox. Nothing is executed |
| script_run | 3 | path, shell, cases | the learner's script is run once per case in a fresh sandbox and every case matches (see below) |
| script_tests | 4 | path, shell, module, reference, mutants | the learner's own `test` blocks pass on the lesson's correct module and fail on every deliberately broken version (see "Schema 4" below) |

Unknown checks are rejected. Paths are workspace-relative. No raw commands,
regex engines, shell evaluation, host selectors or dynamic expressions.
`file_absent` is easy to pass by doing nothing, so a lesson pairs it with a
positive check on the new location (a move is "present there" and "absent here").

### Script checks (v3)

Design and security rules: docs/SCRIPT-VALIDATION-PROPOSAL.md (approved).

```toml
schema_version = 3
[lesson]
shells = ["dksh"]          # exactly one language per scripting lesson

[[objectives]]
id = "greets"
description = "greet.dksh greets the name it is given."
check = { type = "script_run", path = "greet.dksh", shell = "dksh", cases = [
  { args = ["Ada"], stdin = "", stdout = "Hello, Ada!\n", status = 0, timeout_seconds = 5 },
  { args = [], stdout = "usage: greet NAME\n", status = 2, stderr_empty = true },
] }
```

`shell` must be `bash` or `dksh` and the lesson's `shells` must be exactly that one
shell: Bash and DKSH are different languages with separate lessons. A script check
is data only: there is no author code, regular expression or "contains" match.
Cases (1 to 8): `args` (at most 8 strings of at most 256 bytes), `stdin` and
`stdout` (at most 4096 bytes), `status` (0 to 255, required), `stdout` (required),
`timeout_seconds` (1 to 30, default 5; set it to what the task needs) and
`stderr_empty`. Output is compared byte for byte. A timeout, more than 64 KiB of
output, or output that is not UTF-8 text is a failed answer, not an error. Only a
sandbox that cannot run the script is an `error`. What the script printed is shown
to the learner with control characters removed. The expected text is never shown.
Not implemented yet: comparing files the script wrote (`files` in a case).

### Starting folders (v2)

```toml
[[directories]]
path = "inbox"       # workspace-relative safe path
mode = "0755"        # four-digit octal, no special bits
```

At most 64 entries. A folder may be the parent of fixture files or of other
folders. It cannot have the same path as a fixture file, sit under one, or be
listed twice. Folders get their mode after all files are written, deepest first,
so a locked folder (for example `0555`) can still hold its starting files.
All objectives must pass to complete a lesson. Return status pass, fail or
error per objective; distinguish actual incorrect results from inspection
failure. Never grant completion on infrastructure error.

## Content authoring

- lesson.md: title, objectives, explanation, examples and task.
- hints.md: ordered numbered progressively stronger hints.
- solution.md: explanation and at least one verified solution.
- fixtures/: deterministic initial data. The controller must not execute it.
- Markdown the reader shows (implemented): `#` headings, `**bold**`, `` `code` ``,
  `-`/`*` and numbered lists, `>` quotes, `[text](url)` links, tables (shown as
  written) and fenced code blocks. Name the language after the opening fence for
  colour: `console` (lines starting `$ ` are commands; other lines are output),
  `sh`, `bash`, `dksh` or `toml`; `text` and a bare fence are not coloured. A fence
  closes with at least as many backticks as opened it. Other Markdown (images, HTML,
  nested lists beyond one level) is not interpreted.
- Use portable utility invocations or declare profile-specific requirements.
- Include reset expectations and negative tests. Never expect literal command
  replay when an equivalent resulting state is valid.

## Future schema revisions

Campaign graphs, randomized tasks, localization, container/VM requirements,
script validators and advanced checks need their own versioned contracts,
capability checks, and security review before implementation.

## Learning paths index (implemented, optional)

`paths.toml` at the content root fixes the order lessons are offered in.
Without it, each category becomes one path, ordered by prerequisites then id.

```toml
schema_version = 1

[[paths]]
id = "fundamentals"            # lowercase slug, unique
title = "Unix fundamentals"    # shown in the menu
lessons = ["first-steps-001", "terminal-001"]
```

Rules checked by `unixquest validate-content` and by the menu: unknown fields
are rejected, `schema_version` is 1, path ids are unique slugs, every lesson
named exists, no lesson appears twice, and every lesson appears somewhere.
A broken index is reported and the menu falls back to categories. Prerequisites
in each `lesson.toml` still decide what "Continue" offers.

## Schema 4: checking the learner's own tests (`script_tests`)

Status: implemented (used by dksh-009). `schema_version = 4` is needed. Only DKSH has a
built-in test runner (`dksh --test`), so the lesson must list `shells = ["dksh"]` and the
check `shell = "dksh"`.

```toml
check = { type = "script_tests", path = "test_stats.dksh", shell = "dksh",
          module = "stats.dksh", reference = "reference.dksh", mutants = [
  { source = "empty.dksh", hint = "a version that does not handle a list with nothing in it" },
] }
```

- `path`: the learner's test file, in the lab.
- `module`: the file the learner's tests import (a fixture the learner can read).
- `reference`, `mutants[].source`: files under the lesson's `hidden/` folder (not `fixtures/`,
  so they are never copied into the lab). `reference` is the correct module; each mutant is the
  module with one bug. Each is at most 16 KiB of UTF-8 text; 1 to 6 mutants.
- `mutants[].hint`: one short sentence (at most 200 bytes) shown when a learner's tests miss that
  bug. It describes the bug in words and never shows the broken code.

How it is judged: the judge writes `reference` over `module` in a throwaway copy of the workspace
and runs `dksh --test path`. It must exit 0 and report at least one passed test. Then each mutant
is written over `module` and the tests must exit 1 (a test failed). A syntax error (status 2), an
endless loop or a pass on any mutant fails the objective. The learner's own copy of `module` is
never used.
