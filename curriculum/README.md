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
| organize-001 | Sort out a messy folder | files-001 | bash, dksh | draft; schema 2 (`file_absent`) |
| dirs-001 | Folders: make, remove and protect | files-001 | bash, dksh | draft; schema 2 (`dir_exists`, `dir_mode`, `file_absent`) |
| links-001 | Shortcuts with symbolic links | files-001 | bash, dksh | draft; schema 2 (`symlink_target`) |
| editor-001 | Editing text with the edit editor | files-001, redirection-001 | bash, dksh | draft; keys probed on `edit` 2.0.0 through a pty, not by the automated suite (the checker runs the same result with `sed`/`printf`) |
| find-001 | Find the missing log | paths-001 | bash, dksh | draft |
| find-002 | Find by type, size and action | find-001, redirection-001 | bash, dksh | draft; schema 2 (`-type`, `-size +Nc`, `-exec ... +`, checked with GNU find) |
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
| regex-001 | Regular expressions: the basic kind | grep-001 | bash, dksh | draft; BRE with grep and sed (checked with GNU grep 3.12, sed 4.9) |
| regex-002 | Regular expressions: the extended kind | regex-001 | bash, dksh | draft; grep -E and sed -E |
| regex-003 | Regular expressions: the Perl kind | regex-002 | bash, dksh | draft; needs perl; -ne, -pe, lookahead, backreferences |
| textools-002 | Columns: cut, tr and sorting by a field | textools-001 | bash, dksh | draft; cut -d -f, tr, sort -t -k -n -r (checked with GNU coreutils) |
| textools-003 | Find and replace with sed | textools-001 | bash, dksh | draft; `s///`, `g`, `d`, `-n p`, `-i` (checked with GNU sed) |
| pipelines-001 | Chaining tools: pipelines, tee and xargs | grep-001, textools-002, textools-003 | bash, dksh | draft; `uniq -c`, `tee`, `xargs -n` (checked with GNU coreutils; ties in `sort -rn` are not relied on) |
| textools-004 | Columns with awk: sums, tests and totals | textools-002, pipelines-001 | bash, dksh | draft; POSIX awk only; relies on the lab's awk (gawk or mawk; see the sandbox link fix) |
| c-001 | Your first C program | redirection-001 | bash, dksh | draft; musl and clang; needs `clang` in the lab |
| c-002 | Values, types and loops | c-001 | bash, dksh | draft; needs `clang` |
| c-003 | Functions, headers and separate files | c-002, textools-004 | bash, dksh | draft; needs `clang`, `nm`, `awk` |
| c-004 | Static and dynamic linking | c-003, textools-004 | bash, dksh | draft; needs `clang`, `readelf`, `awk`; counts use awk because `grep -c` exits 1 on zero in dksh |
| c-005 | Map files: what the linker did | c-004 | bash, dksh | draft; shows the LLD map format; needs `clang`, `size` |
| c-006 | Debugging with gdb and lldb | c-005 | bash, dksh | draft; needs `clang`, `gdb`; ptrace must be allowed in the lab |
| c-007 | Pointers and arrays | c-003, editor-001 | bash, dksh | draft; learner completes ptrs.c; needs `clang` |
| c-008 | Strings: arrays of characters | c-007 | bash, dksh | draft; learner completes mystr.c; needs `clang` |
| c-010 | Structs: your own data types | c-007 | bash, dksh | draft; learner completes shapes.c; covers padding and sizeof |
| c-011 | Memory on the heap: malloc and free | c-010 | bash, dksh | draft; a growing array with realloc; leak tools (valgrind, ASan) are mentioned, not required |
| c-012 | Reading and writing files with stdio | c-008, sys-001 | bash, dksh | draft; fopen, fgets, sscanf, fprintf, stderr |
| sys-001 | System calls: talking to the kernel | c-008 | bash, dksh | draft; open/read/write/close; learner completes mycat.c; strace is optional |
| sys-002 | Raw system calls, with no C library | sys-001 | bash, dksh | draft; **x86-64 Linux only** (inline assembly, call numbers) |
| c-009 | extern, static and names between files | c-004, textools-004 | bash, dksh | draft; includes an x86-64 assembly function (add.s) |
| xc-001 | Cross compiling: building for another CPU | c-004, textools-004 | bash, dksh | draft; stops at object files (no sysroot in the lab); the full-program recipe is described, not run |
| bare-001 | Bare metal: C with no operating system | xc-001, sys-002 | bash, dksh | draft; RISC-V, clang + lld; checks layout, does not run it (QEMU optional, not required) |
| make-001 | Make: build only what changed | c-003 | bash, dksh | draft; GNU Make 4; needs `make`, `clang` |
| make-002 | Make: variables, pattern rules and dependencies | make-001 | bash, dksh | draft; checked with `make -n` plans (GNU Make 4) |
| cdata-001 | A stack in an array | c-003, editor-001 | bash, dksh | draft; learner completes stack.c; needs `clang` |
| cdata-002 | A linked list | c-011, cdata-001 | bash, dksh | draft; push, append, remove (pointer to pointer), reverse, free |
| cdata-003 | A queue in a ring buffer | cdata-001 | bash, dksh | draft; modulo wrap-around, head and count |
| cdata-004 | A hash table | cdata-002 | bash, dksh | draft; djb2 hash, chaining, heap-copied keys; a missing free is not detected by the check |

## scripting (DKSH track first)

Scripting lessons use schema 3 (checks that run the learner's script in a throwaway
sandbox, docs/SCRIPT-VALIDATION-PROPOSAL.md). Bash and DKSH are different
languages, so each lesson teaches exactly one (`shells` has one entry) and the DKSH
lessons come first. Bash scripting lessons are planned and not written yet.

| Lesson | Title | Requires | Shells verified | Status |
| --- | --- | --- | --- | --- |
| dksh-001 | Your first DKSH script | redirection-001 | dksh | draft; schema 3 (`script_syntax`, `script_run`) |
| dksh-002 | Script arguments and options | dksh-001 | dksh | draft; schema 3 |
| dksh-003 | Exit status: telling the shell how it went | dksh-002 | dksh | draft; schema 3 |
| dksh-004 | Making decisions in a script | dksh-003 | dksh | draft; schema 3 |
| dksh-005 | Lists and loops | dksh-004 | dksh | draft; schema 3 |
| dksh-006 | Functions: naming a piece of work | dksh-005 | dksh | draft; schema 3 |
| dksh-007 | Reading input and files | dksh-006 | dksh | draft; schema 3 |
| dksh-008 | When things go wrong: try, catch, finally | dksh-007 | dksh | draft; schema 3 |
| dksh-009 | Testing your code with dksh --test | dksh-006, dksh-008 | dksh | draft; schema 4 (mutation check: your tests must catch hidden broken versions) |
| dksh-010 | Finding and fixing bugs | dksh-008 | dksh | draft; schema 3 |
| dksh-011 | A menu for your script: the ui library | dksh-010 | dksh | draft; schema 3 |
| dksh-012 | When a command fails on purpose | dksh-003, textools-004 | dksh | draft; `capture()`, `|| true` and `try` (verified on dksh alpha.6) |
| bash-001 | Your first Bash script | redirection-001 | bash | draft; schema 3, adds a `file_mode` check on the script |
| bash-002 | Script arguments and options | bash-001 | bash | draft; schema 3 (`getopts`; short options only) |
| bash-003 | Exit status: telling the shell how it went | bash-002 | bash | draft; schema 3 |
| bash-004 | Making decisions in a script | bash-003 | bash | draft; schema 3 |
| bash-005 | Lists and loops | bash-004 | bash | draft; schema 3 (glob order is the C locale's, which is what the lab uses) |
| bash-006 | Functions: naming a piece of work | bash-005 | bash | draft; schema 3 |
| bash-007 | Reading input and files | bash-006 | bash | draft; schema 3 |
| bash-008 | When things go wrong: set -e, traps and checks | bash-007 | bash | draft; schema 3 |
| bash-009 | Finding and fixing bugs | bash-008 | bash | draft; schema 3 |
| bash-010 | Stopping on failure: set -e | bash-009, textools-004 | bash | draft; `set -eu`, `|| true`, `|| rc=$?`, pipefail (verified on bash 5.3) |
| mission-001 | Mission: the misplaced log | grep-001, find-001 | bash, dksh | draft; schema 2; a story with symptoms, several correct ways (missions path) |
| mission-002 | Mission: permission denied | permissions-002 | bash, dksh | draft; schema 2; modes of a script, a key, a page and a folder |
| mission-003 | Mission: tidy the downloads folder | organize-001, globbing-001 | bash, dksh | draft; schema 2; hidden files and look-alike names must stay |

Planned next in this track: arguments and exit status, conditionals, loops,
functions, reading input, errors and debugging; then the same topics for Bash.
