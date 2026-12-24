# Curriculum

All lessons are written for a complete beginner (see the template in
docs/LESSON-AUTHORING.md) and their example screens are executed by a checker.
Lessons are authored and checked against schema v1 (and v2 where a lesson needs folders, absence or links); see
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
| files-001 | Tidy the inbox | paths-001 | bash, dksh | draft; copy, move, remove, proved by a saved listing (schema 1) |
| organize-001 | Sort a messy folder | files-001 | bash, dksh | draft; schema 2 (`file_absent`) |
| dirs-001 | Folders | files-001 | bash, dksh | draft; schema 2 (`dir_exists`, `dir_mode`, `file_absent`) |
| links-001 | Symbolic links | files-001 | bash, dksh | draft; schema 2 (`symlink_target`) |
| editor-001 | The edit editor | files-001, redirection-001 | bash, dksh | draft; keys probed on `edit` 2.0.0 through a pty, not by the automated suite (the checker runs the same result with `sed`/`printf`) |
| find-001 | Find the missing log | paths-001 | bash, dksh | draft |
| find-002 | Find by type and size | find-001, redirection-001 | bash, dksh | draft; schema 2 (`-type`, `-size +Nc`, `-exec ... +`, checked with GNU find) |
| permissions-002 | Fix four modes | permissions-001 | bash, dksh | draft |
| permissions-001 | Protect the secret | terminal-001 | bash, dksh | draft; the engine tests use it as their fixture |

`paths.toml` fixes the order learners meet lessons in (docs/LESSON-FORMAT.md).

Planned from docs/CURRICULUM.md and not yet written: archive a project (needs a way
to inspect archives, which has its own security review), read a manual. Suggested order:
first-steps-001, terminal-001, paths-001, files-001, organize-001, dirs-001, links-001, hidden-001, quoting-001, globbing-001,
redirection-001, find-001, then permissions-001 and -002.

## text

| Lesson | Title | Requires | Shells verified | Status |
| --- | --- | --- | --- | --- |
| textools-001 | Sort, unique and count | redirection-001 | bash, dksh | draft |
| viewing-001 | Peek at long files | redirection-001 | bash, dksh | draft; head, tail, wc -l, picking one line |
| grep-001 | Search inside files | viewing-001 | bash, dksh | draft; grep -i, -v, -c, -rl (checked with ugrep 7.8 as grep) |
| regex-001 | Basic regex | grep-001 | bash, dksh | draft; BRE with grep and sed (checked with GNU grep 3.12, sed 4.9) |
| regex-002 | Extended regex | regex-001 | bash, dksh | draft; grep -E and sed -E |
| regex-003 | Perl regex | regex-002 | bash, dksh | draft; grep -P and -o, lookahead, backreferences |
| textools-002 | cut, tr and sort | textools-001 | bash, dksh | draft; cut -d -f, tr, sort -t -k -n -r (checked with GNU coreutils) |
| textools-003 | Replace with sed | textools-001 | bash, dksh | draft; `s///`, `g`, `d`, `-n p`, `-i` (checked with GNU sed) |
| pipelines-001 | Pipelines and xargs | grep-001, textools-002, textools-003 | bash, dksh | draft; `uniq -c`, `tee`, `xargs -n` (checked with GNU coreutils; ties in `sort -rn` are not relied on) |
| textools-004 | Columns with awk | textools-002, pipelines-001 | bash, dksh | draft; POSIX awk only; relies on the lab's awk (gawk or mawk; see the sandbox link fix) |
| c-001 | First C program | redirection-001 | bash, dksh | draft; musl and clang; needs `clang` in the lab |
| c-002 | Types and loops | c-001 | bash, dksh | draft; needs `clang` |
| c-003 | Functions and headers | c-002, textools-004 | bash, dksh | draft; needs `clang`, `nm`, `awk` |
| c-004 | Linking | c-003, textools-004 | bash, dksh | draft; needs `clang`, `readelf`, `awk`; counts use awk because `grep -c` exits 1 on zero in dksh |
| c-005 | Map files | c-004 | bash, dksh | draft; shows the LLD map format; needs `clang`, `size` |
| c-006 | gdb and lldb | c-005 | bash, dksh | draft; needs `clang`, `gdb`; ptrace must be allowed in the lab |
| c-007 | Pointers and arrays | c-003, editor-001 | bash, dksh | draft; learner completes ptrs.c; needs `clang` |
| c-008 | Strings | c-007 | bash, dksh | draft; learner completes mystr.c; needs `clang` |
| c-010 | Structs | c-007 | bash, dksh | draft; learner completes shapes.c; covers padding and sizeof |
| c-011 | Heap memory | c-010 | bash, dksh | draft; a growing array with realloc; leak tools (valgrind, ASan) are mentioned, not required |
| c-012 | Files with stdio | c-008, sys-001 | bash, dksh | draft; fopen, fgets, sscanf, fprintf, stderr |
| sys-001 | System calls | c-008 | bash, dksh | draft; open/read/write/close; learner completes mycat.c; strace is optional |
| sys-002 | Raw system calls | sys-001 | bash, dksh | draft; **x86-64 Linux only** (inline assembly, call numbers) |
| c-009 | extern and static | c-004, textools-004 | bash, dksh | draft; includes an x86-64 assembly function (add.s) |
| xc-001 | Cross compiling | c-004, textools-004 | bash, dksh | draft; stops at object files (no sysroot in the lab); the full-program recipe is described, not run |
| bare-001 | Bare metal C | xc-001, sys-002 | bash, dksh | draft; RISC-V, clang + lld; checks layout, does not run it (QEMU optional, not required) |
| make-001 | Make basics | c-003 | bash, dksh | draft; GNU Make 4; needs `make`, `clang` |
| make-002 | Make pattern rules | make-001 | bash, dksh | draft; checked with `make -n` plans (GNU Make 4) |
| cdata-001 | Array stack | c-003, editor-001 | bash, dksh | draft; learner completes stack.c; needs `clang` |
| cdata-002 | A linked list | c-011, cdata-001 | bash, dksh | draft; push, append, remove (pointer to pointer), reverse, free |
| cdata-003 | Ring buffer queue | cdata-001 | bash, dksh | draft; modulo wrap-around, head and count |
| cdata-004 | A hash table | cdata-002 | bash, dksh | draft; djb2 hash, chaining, heap-copied keys; a missing free is not detected by the check |

## scripting (DKSH track first)

Scripting lessons use schema 3 (checks that run the learner's script in a throwaway
sandbox, docs/SCRIPT-VALIDATION-PROPOSAL.md). Bash and DKSH are different
languages, so each lesson teaches exactly one (`shells` has one entry) and the DKSH
lessons come first. Bash scripting lessons are planned and not written yet.

| Lesson | Title | Requires | Shells verified | Status |
| --- | --- | --- | --- | --- |
| dksh-001 | First DKSH script | redirection-001 | dksh | draft; schema 3 (`script_syntax`, `script_run`) |
| dksh-002 | Arguments and options | dksh-001 | dksh | draft; schema 3 |
| dksh-003 | Exit status | dksh-002 | dksh | draft; schema 3 |
| dksh-004 | Making decisions | dksh-003 | dksh | draft; schema 3 |
| dksh-005 | Lists and loops | dksh-004 | dksh | draft; schema 3 |
| dksh-006 | Functions | dksh-005 | dksh | draft; schema 3 |
| dksh-007 | Reading input | dksh-006 | dksh | draft; schema 3 |
| dksh-008 | try, catch, finally | dksh-007 | dksh | draft; schema 3 |
| dksh-009 | Testing with dksh | dksh-006, dksh-008 | dksh | draft; schema 4 (mutation check: your tests must catch hidden broken versions) |
| dksh-010 | Debugging | dksh-008 | dksh | draft; schema 3 |
| dksh-011 | Script menus | dksh-010 | dksh | draft; schema 3 |
| dksh-012 | Expected failures | dksh-003, textools-004 | dksh | draft; `capture()`, `|| true` and `try` (verified on dksh alpha.6) |
| bash-001 | First Bash script | redirection-001 | bash | draft; schema 3, adds a `file_mode` check on the script |
| bash-002 | Arguments and options | bash-001 | bash | draft; schema 3 (`getopts`; short options only) |
| bash-003 | Exit status | bash-002 | bash | draft; schema 3 |
| bash-004 | Making decisions | bash-003 | bash | draft; schema 3 |
| bash-005 | Lists and loops | bash-004 | bash | draft; schema 3 (glob order is the C locale's, which is what the lab uses) |
| bash-006 | Functions | bash-005 | bash | draft; schema 3 |
| bash-007 | Reading input | bash-006 | bash | draft; schema 3 |
| bash-008 | Errors and traps | bash-007 | bash | draft; schema 3 |
| bash-009 | Debugging | bash-008 | bash | draft; schema 3 |
| bash-010 | Stopping on failure | bash-009, textools-004 | bash | draft; `set -eu`, `|| true`, `|| rc=$?`, pipefail (verified on bash 5.3) |
| mission-001 | Mission: misplaced log | grep-001, find-001 | bash, dksh | draft; schema 2; a story with symptoms, several correct ways (missions path) |
| mission-002 | Mission: access denied | permissions-002 | bash, dksh | draft; schema 2; modes of a script, a key, a page and a folder |
| mission-003 | Mission: downloads | organize-001, globbing-001 | bash, dksh | draft; schema 2; hidden files and look-alike names must stay |

Planned next in this track: arguments and exit status, conditionals, loops,
functions, reading input, errors and debugging; then the same topics for Bash.
