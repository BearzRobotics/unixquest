# Lesson pack format, proposed schema version 1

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
| schema_version | integer, exactly 1 |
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
| fixtures | optional array of source, path, mode tables |
| objectives | nonempty array of objective tables |

Fixture source is a regular file beneath fixtures/; path is destination relative
to the learner's workspace. Mode is a four-digit octal string such as "0644"
(permission bits only; no setuid/setgid/sticky in v1). The controller creates
parent directories safely and must reject conflicting destination paths.

Each objective contains unique id (slug), description (text), and check
(an inline table). v1 check types:

| check.type | Required fields | Success |
| --- | --- | --- |
| file_exists | path | regular file exists (not a symlink) |
| file_mode | path, mode | regular file permission bits exactly match mode |
| file_contents | path, text | exact UTF-8 bytes equal text including newlines |

Unknown checks are rejected. Paths are workspace-relative. No raw commands,
regex engines, shell evaluation, host selectors or dynamic expressions in v1.
All objectives must pass to complete a lesson. Return status pass, fail or
error per objective; distinguish actual incorrect results from inspection
failure. Never grant completion on infrastructure error.

## Content authoring

- lesson.md: title, objectives, explanation, examples and task.
- hints.md: ordered numbered progressively stronger hints.
- solution.md: explanation and at least one verified solution.
- fixtures/: deterministic initial data. The controller must not execute it.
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
