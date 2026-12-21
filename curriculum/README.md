# Curriculum

All lessons are written for a complete beginner (see the template in
docs/LESSON-AUTHORING.md) and their example screens are executed by a checker.
Lessons are authored and checked against schema v1; see
docs/LESSON-AUTHORING.md. Nothing here is a finished course. "Draft" means the
manifest validates and the solutions pass in a bubblewrap sandbox with the
listed shells, but no real lab controller, learner testing or review has
happened yet.

## fundamentals

| Lesson | Title | Requires | Shells verified | Status |
| --- | --- | --- | --- | --- |
| first-steps-001 | Your first command | none | bash, dksh | draft |
| terminal-001 | Meet the terminal | first-steps-001 | bash, dksh | draft |
| paths-001 | Where am I? | terminal-001 | bash, dksh | draft |
| redirection-001 | Pipes and redirection | terminal-001 | bash, dksh | draft |
| hidden-001 | Hidden files | terminal-001 | bash, dksh | draft |
| quoting-001 | Spaces in file names | terminal-001 | bash, dksh | draft |
| globbing-001 | Wildcards | terminal-001 | bash, dksh | draft |
| files-001 | Tidy the inbox | paths-001 | bash, dksh | draft; copy, move, remove, proved by a saved listing |
| find-001 | Find the missing log | paths-001 | bash, dksh | draft |
| permissions-002 | Fix four modes | permissions-001 | bash, dksh | draft |
| permissions-001 | Protect the secret | terminal-001 | bash, dksh | draft; the engine tests use it as their fixture |

`paths.toml` fixes the order learners meet lessons in (docs/LESSON-FORMAT.md).

Planned from docs/CURRICULUM.md and not yet written: organize a messy
workspace, archive a project, read a manual. Organize needs a "file absent"
check and archive needs a way to inspect archives; see
docs/SCHEMA-V2-PROPOSAL.md (proposed, not approved). Suggested order:
first-steps-001, terminal-001, paths-001, files-001, hidden-001, quoting-001, globbing-001,
redirection-001, find-001, then permissions-001 and -002.

## text

| Lesson | Title | Requires | Shells verified | Status |
| --- | --- | --- | --- | --- |
| textools-001 | Sort, unique and count | redirection-001 | bash, dksh | draft |
| viewing-001 | Peek at long files | redirection-001 | bash, dksh | draft; head, tail, wc -l, picking one line |
| grep-001 | Search inside files | viewing-001 | bash, dksh | draft; grep -i, -v, -c, -rl (checked with ugrep 7.8 as grep) |
