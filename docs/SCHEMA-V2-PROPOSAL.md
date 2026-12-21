# Lesson schema v2: proposal

Status: **proposed, not implemented, not approved.** `src/content.dksh` rejects
`schema_version = 2` today. This page exists so the decision is recorded before
code. Schema v1 stays frozen and valid.

## Why

Lessons in docs/CURRICULUM.md cannot be validated with the three v1 checks:

| Lesson idea | Missing capability |
| --- | --- |
| Organize a messy workspace (move, rename, delete) | tell `mv` from `cp`; detect a deleted file |
| Make and remove directories | a directory with no files in it |
| Links | a symbolic link and where it points |
| Directory permissions (0700 vs 0755) | `file_mode` is for regular files only |

Archives (tar/gzip contents) are **not** proposed here. Inspecting an archive
means parsing untrusted bytes on the host; that needs its own security review.

## Proposed additions

New check types, same rules as v1 (workspace-relative safe paths, no commands,
no regex, no dynamic expressions). All inspect with `lstat` and never follow a
link out of the workspace.

| check.type | Fields | Pass when |
| --- | --- | --- |
| dir_exists | path | a real directory (not a symlink) is at path |
| dir_mode | path, mode | directory permission bits equal mode |
| file_absent | path | nothing at all exists at path (a link also counts as something) |
| symlink_target | path, target | path is a symlink whose stored target text equals target; target must itself be a safe relative path that stays inside the workspace |

New fixture-adjacent table so a lesson can start with an empty directory:

```toml
[[directories]]
path = "inbox"
mode = "0755"
```

Rules: same path validation and conflict checks as fixtures (a directory
cannot sit under a fixture file); modes are four-digit octal with no special
bits; at most 64 entries.

## Compatibility and security

- `schema_version` becomes 2 only when a manifest uses these. A v2 reader
  also reads v1; a v1 reader rejects v2 (as v1 requires).
- `file_absent` must report `error`, not `pass`, when the inspector cannot
  tell (permission error, backend failure). Absence is never inferred from a
  failed inspection.
- Learner-created symlinks are untrusted. The inspector reads the link text
  with `readlink`-style calls and compares strings; it never resolves or opens
  it.
- Content tests needed before approval: each new check against a link,
  loop, special file, race (replaced between checks), over-long and non-UTF-8
  names, and an inspection error.

## Open questions

1. Is `file_absent` too easy to pass by doing nothing? Lessons would pair it
   with a positive check on the new location (move = present there and absent
   here).
2. Should `symlink_target` accept an absolute target inside the lab (the lab
   root path is controller-defined)? Proposal: relative targets only.
3. Do directories need ownership or timestamp checks? Proposal: no.

## Decision

Pending maintainer approval. Until then, lessons use v1 only.
