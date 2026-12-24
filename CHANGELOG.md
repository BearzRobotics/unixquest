# Changelog

## Unreleased

## 0.4.0 - 2026-12-24

- Path entries show progress as `(3/16)` so the names are not cut off.
- Split view: a status box under the menu shows your rank, XP and awards, and what
  completing the highlighted lesson or path would give. It needs a window of 15 rows or more.
- Shorter lesson names (22 characters at most). In the split view the left panel lists
  only the name, marked `[done]` or `[review]`; the page beside it has the id, XP and
  prerequisites. Progress is kept: lesson ids and revisions are unchanged.

## 0.3.1 - 2026-12-24

- Fixed: 18 lesson fixture files named `*.log` were ignored by git, so the 0.1.0 to 0.3.0
  archives lack them and the lessons using them do not load. `tests/check-tracked.sh`
  now fails if any file under `curriculum/` or `tests/` is ignored or untracked.

## 0.3.0 - 2026-12-23

- Packaging: no new dependencies. regex-003 needs a `grep` with `-P` (GNU grep built with PCRE2).

- Lesson code is laid out over several lines (one statement per line) in lessons, hints,
  solutions and example files. The screen checker accepts commands continued with `> `.

- New path "Regular expressions" (draft): regex-001 basic, regex-002 extended and regex-003
  Perl style, each with its strengths and weaknesses. regex-003 uses `grep -P`.

## 0.2.0 - 2026-12-23

- Packaging: docs/PACKAGING.md lists the install layout and every runtime dependency.

- C track (draft): c-012 file I/O with stdio, make-002 variables, pattern rules and header
  dependencies (checked with `make -n`), cdata-003 queue in a ring buffer, cdata-004 hash table.

- The "C and Make" learning path is split into "C: the language" (c-001 to c-003, c-007, c-008, c-010,
  c-011) and "C: building and debugging" (c-004 to c-006, make-001).

- C track: c-010 Structs, c-011 Memory on the heap (malloc, realloc, free) and cdata-002 A linked list
  (draft). Same format as before: the learner completes a C file and the checked result is the
  program's output.

- C systems track (draft, new path "C: systems programming"): sys-001 system calls through the C
  wrappers, sys-002 raw system calls with inline assembly and no libc (x86-64 only), c-009 extern,
  static and linking by name (with an assembly function), xc-001 cross compiling with
  `clang --target`, bare-001 bare-metal RISC-V with a linker script. Verified in the Ubuntu lab;
  the toolchain commands were also tried (outside the lab) on FenrirOS.

- C track: c-007 Pointers and arrays and c-008 Strings (draft). Learners complete a C file against a
  fixed test program; the checked result is the program's output.

- New lesson bash-010 "Stopping on failure: set -e": `set -e`, `set -u`, `pipefail`, and keeping
  a script going after an expected failure (`|| true`, `|| rc=$?`); compares with DKSH.

- New lesson dksh-012 "When a command fails on purpose": why `grep -c` with a zero count stops a
  DKSH script, and how `|| true`, `capture()` and `try`/`catch` differ. dksh-003 points to it.

- C and Make track (draft, 8 lessons, new paths "C and Make" and "C: building data types"): first
  program, types and loops, headers and separate files, static and dynamic linking, map files,
  gdb and lldb, Make, and a stack in an array with ASCII diagrams. All target musl and clang
  (the FenrirOS compiler). Verified in the Ubuntu lab; the FenrirOS lab run is still to do.
- Lessons can list programs they need (`environment.requires`). If one is missing, unixquest says
  which package to install for apt, dnf, pacman or apk, and does not start the lab. It never
  installs anything itself (src/tools.dksh).
- Code blocks wider than 80 columns are kept whole in the lesson pager (for wide diagrams).

- Reference (implemented): a searchable list of every term the lessons define (from each lesson's
  "Words you will meet"), with the lesson that teaches it; Enter opens that lesson.
- Settings (implemented): default shell (ask, bash or dksh), two-pane screens on or off, colour on or
  off, back up and restore your progress, and where your files are. Saved in
  XDG_CONFIG_HOME/unixquest/settings.json (schema 1); a broken file is reported and moved aside, not
  overwritten. Backups are copies of progress.json in the data folder's backups/ (progress is
  saved by itself after every lesson; backups are for keeping a copy aside).
- Every menu that lists things now has the left-menu/right-page layout (learning paths, lessons,
  Practice, the practice lab, Progress, the shell question), with Tab, Left and Right to move the keys.

- Two-pane screens (main menu and lesson screen) have a focus: Tab or Right gives the keys to the page
  (Up/Down then scroll it), Tab or Left or Esc gives them back to the menu. The side with the keys is
  marked with `*` in its frame title, and the bottom line says what the keys do. PageUp/PageDown, space,
  Home and End scroll the page from either side; a click chooses the side.
- The main menu is also a left-hand menu with a page on the right: the next lesson, each learning
  path with how many lessons are done, missions, practice, progress (XP, rank, achievements) and
  notes for the parts not built yet. Same fallbacks as the lesson screen.
- The lesson screen is a left-hand menu with a right-hand page: the lesson, the hints revealed so far
  and the solution show on the page as you move through the menu. Enter on "Read the lesson" opens the
  full-screen reader; Enter on "Show the solution" reveals it (no extra question), a second Enter opens it
  full screen. On a small or plain terminal (under 70x12, NO_COLOR, TERM=dumb) it is the old plain menu.
- Fixed: hints, check results ("PASS / NOT YET"), "Lesson completed!" and every other message were
  printed and then immediately painted over by the next menu, so they could not be seen on a
  real terminal. Messages now wait and appear on a notice screen (Enter, q or Esc to go on) before
  the next menu. Messages before the lab shell starts are printed on the normal screen.
  Tested on a real pseudo-terminal (tests/tui-pty.test.dksh).
- Lessons and solutions are no longer shown as raw Markdown, and shell commands and code
  are coloured. On a colour terminal a small full-screen reader (src/pager.dksh) shows
  headings, bold, code and lists with style; commands (`$ ` lines in `console` blocks, and
  `sh`/`bash` blocks) get a coloured prompt, command, options, strings, variables, pipes and
  redirections, and `dksh` and `toml` blocks get keywords, numbers, strings and comments.
  With NO_COLOR, TERM=dumb or no terminal the reader shows plain text: the `#`, `**` and
  backtick marks are removed, headings are underlined, code is indented and hard-wrapped
  lines are joined. Lesson text still cannot inject terminal codes (tests/markdown.test.dksh,
  tests/highlight.test.dksh). Text is never wider than 80 columns: the reader centres an
  80-column page in a wider window, and the plain version is wrapped with a hanging indent
  under list marks. Code blocks and tables are not rewrapped.

## 0.1.0 - 2026-12-22

First tagged release. Early software: it runs from the source tree (no installer),
needs dksh 0.16.0-alpha.6 or newer, bubblewrap, bash and `timeout`, and runs on
Linux only. See docs/ROADMAP.md for what is and is not built (no container, VM or
network labs yet; no embedded terminal; no exams).

- Escape now goes back one screen in every menu and quits from the home menu.
  It already did in menus; the exception was the practice lab, where the "leave
  the lab?" question treated Escape as "no" and trapped the learner. Now a second
  Escape there leaves the lab. Tested with scripted screens and on a real
  terminal. Also: the installed dksh is 0.16.0-alpha.6 and the full suite passes on
  it (578 transcript checks).

- Script validation, milestone 0.4.0 groundwork (approved design in
  docs/SCRIPT-VALIDATION-PROPOSAL.md): lesson schema 3 with `script_syntax` and
  `script_run` checks, a backend `judge` operation that runs a learner's script in
  a throwaway sandbox on a copy of the workspace, and exact, data-only comparison
  in the validator. One language per scripting lesson.
- First scripting lesson: dksh-001 "Your first DKSH script" (path "Scripting with
  DKSH"), verified by the solution checker, the transcript checker, a real-backend
  engine test and a typed session through the real menu with a real dksh shell.
  31 deliberate breakages of the new code were each caught by a test.
- dksh-002 "Script arguments and options" (`cli.parse`: switches, options with values, leftover
  words, automatic exit status 2 for wrong use), verified by the solution and transcript checkers.
- dksh-003 "Exit status" (`status()`, `exit(n)`, scripts that stop on failure, `if`/`||` on commands).
- dksh-004 "Making decisions" (`if`/`else if`, comparison and logic operators, `path.type`, `path.stat`).
- dksh-005 "Lists and loops" (`for`, `while`, ranges, `continue`/`break`, `file.list`, accumulators).
- dksh-006 "Functions: naming a piece of work" (`fn`, parameters, `return`, defaults, scope).
- dksh-007 "Reading input and files" (standard input, `file.lines`, `input()`, trimming and splitting, writing files).
- dksh-008 "When things go wrong: try, catch, finally" (`try`/`catch`/`finally`, error classes, `error()`).
- dksh-010 "Finding and fixing bugs" (`dksh -n`, `--explain`, `-x`, `printErr`, a broken script to repair).
- dksh-011 "A menu for your script: the ui library" (`ui.menu`, `ui.confirm`, `ui.input`, `ui.view`; tested through the text-level fallback).
- Bash scripting track (path "Scripting with Bash"), bash-001 to bash-009, as separate lessons from the DKSH track: first script and `chmod`, `getopts`, `$?` and `exit`, `[ ]`/`[[ ]]`/`case`, loops and globs, functions with `local`, `while read`, `set -euo pipefail` and `trap`, and `bash -n`/`-x`/`-u`. Each has a hands-on script checked by running it, and a verified solution plus deliberately wrong versions.
- textools-002 "Columns: cut, tr and sorting by a field" textools-004 "Columns with awk", editor-001 "Editing text with the edit editor", find-002 "Find by type, size and action", textools-003 "Find and replace with sed" and pipelines-001 "Chaining tools" (checked by the contents of the files the learner makes).
- Milestone 0.5.0 (in progress): ranks (Apprentice to Unix Master) and achievements derived from progress and shown on the progress screen and in `unixquest progress`; the Practice menu repeats completed lessons without extra XP; the Missions menu lists the new `missions` path with mission-001 to mission-003.
- dksh-009 "Testing your code with dksh --test", checked by a mutation check: schema 4 `script_tests`, judge mode `test` with an `overlay` of trusted files, hidden broken versions of a module (see docs/LESSON-FORMAT.md).

- Proposal (not implemented, not approved): docs/SCRIPT-VALIDATION-PROPOSAL.md,
  a data-only way to check learners' scripts by running them in a separate judge
  sandbox, for milestone 0.4.0.

- Lesson schema version 2 (approved 2026-12-21, docs/SCHEMA-V2-PROPOSAL.md): new
  checks `dir_exists`, `dir_mode`, `file_absent`, `symlink_target`, and
  `[[directories]]` for empty starting folders. A version 1 manifest that uses
  them is rejected. The backend contract gained folder fixtures and the
  `readlink` inspect operation; the inspector reads a link's stored text
  without following it, and that text is never shown to the learner.
- Folders created only because a fixture file is inside them now get mode 0755,
  not the host umask (FenrirOS showed 0775).
- Lessons using it: organize-001 (move, rename, delete), dirs-001 (make, remove
  and protect folders), links-001 (symbolic links), all verified with both shells.
- Tests: tests/validator-v2.test.dksh, tests/bwrap-engine-v2.test.dksh and new
  cases in content, bwrap-labs and bwrap-inspect (hostile links, loops, FIFOs,
  races, odd names, failed inspections). 22 deliberate breakages of the new code
  were each caught by a test.
- An unknown check type is now always an `error`, even when the path is missing.

- Lab shells now run with `umask 022`. On FenrirOS the user umask is 002, so new
  files were `-rw-rw-r--` and the permissions lessons showed the wrong mode.
  Found by running the transcript verifier there (4 failures, now 0).

- `unixquest doctor`: checks the OS, user, bubblewrap version, timeout, bash,
  /proc and the sandbox self-test; prints [ok]/[MISSING]/[note] lines and what to
  do; changes nothing; exit 3 when something required is missing. The top-level
  help no longer says labs are unavailable.

- Lessons viewing-001 (head, tail, wc) and grep-001 (grep -i/-v/-c/-rl), verified
  with both shells (solutions, wrong attempts, tested transcripts).
- Lesson files-001 "Tidy the inbox" (cp, mv, rm), with verified solutions and wrong
  attempts for bash and dksh; tests no longer hardcode the number of lessons.

- Milestone 0.2.0 gate evidence: permissions-001 is completed end to end through
  the real menu, a real bubblewrap lab and a typed session, once with bash and
  once with dksh, plus a wrong-then-corrected attempt and a restart that keeps the
  completion and awards no second XP (tests/bwrap-shell-pty.test.dksh).
- Fixed a test that executed `touch PWNED` on the host (double-quoted dksh
  literal); it now asserts nothing is executed.

- Process limit for the lab shell: `ulimit -u` = the user's task count + 512
  (no sudo); refused if the count cannot be read. Tests include a real bounded
  fork bomb. Wrapper now runs under bash.
- Lessons that are not the built-in curriculum ask for confirmation before a lab
  shell opens (output is unfiltered). Links and copies of the curriculum count as
  not built in.
- Probe tolerates the kernel's unconfigured tunnel devices (e.g. `sit0`, seen on
  FenrirOS) and additionally requires that the sandbox has no network route.
- Tested on FenrirOS (SELinux): see docs/BACKEND-BWRAP.md "Tested on other
  systems". The Ctrl-C failures there were the test helper's (it ran commands
  through the login shell); tests/pty-drive.sh now pins bash.

- Initial repository template: product/agent requirements, curriculum plan,
  proposed lesson schema, security requirements, roadmap and example lesson.
- Runtime probes (tests/probes/) and a first compatibility record for dksh
  0.16.0-alpha.5 in docs/DKSH-COMPATIBILITY.md.
- src/content.dksh: schema-v1 manifest validation, lesson directory loader and
  pack checks, with tests in tests/content.test.dksh.
- Draft lessons terminal-001, paths-001 and redirection-001, curriculum/README.md
  and docs/LESSON-AUTHORING.md; tests/verify-solutions.dksh checks every lesson.
- Draft lessons hidden-001, quoting-001, globbing-001, find-001 and
  permissions-002; docs/SCHEMA-V2-PROPOSAL.md (proposal only).
- Lessons rewritten for complete beginners (new first-steps-001, glossary,
  guided walkthroughs, recovery help); tests/verify-transcripts.dksh executes
  the example screens.
- Draft lesson textools-001 (sort, uniq, wc) in a new `text` category.
- `bin/unixquest` with `--help`, `--version` and `validate-content PATH`
  (src/cli.dksh, src/version.dksh), man page docs/manpages/unixquest.md and
  tests/cli.test.dksh. Other commands exit 3 as not implemented.
- Menu (src/tui.dksh), progress store (src/progress.dksh), lesson library and
  learning-path index (src/library.dksh, curriculum/paths.toml), validator,
  lesson engine and backend contract with Unavailable and Fake backends;
  `unixquest list`, `unixquest progress`, `--content DIR`; tests for each and
  tests/run-tests.sh. permissions-001 now requires terminal-001.
- docs/BACKEND-BWRAP.md (design proposal) and tests/probes/bwrap-limits.sh,
  tests/probes/ptyjobs.dksh (runtime probes).
- src/bwrap.dksh: the bubblewrap backend's `probe` only (live self-test;
  refuses as root, on old bwrap, or when any protection is not observed).
  `--disable-userns` is mandatory.
- Bubblewrap backend lab folders: `create`, `setup`, `close`, `recover_orphans`
  with canary tests (tests/bwrap-labs.test.dksh).
- Bubblewrap backend `inspect` (trusted inspector in a read-only sandbox) and
  `reset`; `backend.fileProblem` so an oversized, binary or unreadable learner
  file is a failed answer instead of an infrastructure error; real-backend
  engine tests (tests/bwrap-inspect.test.dksh, tests/bwrap-engine.test.dksh).
- Bubblewrap `interactive`: a hand-off shell on the real terminal with limits
  (a fixed `ulimit` wrapper that fails closed, `timeout`), a status file from
  `--json-status-fd`, and a terminal that is restored on every path. Ctrl-C ends
  the lab shell (the controller traps it and survives); no job control. The menu
  uses the real backend and explains how to leave; pseudo-terminal and menu
  end-to-end tests (tests/bwrap-shell*.test.dksh, tests/pty-drive.sh).
- Not implemented: and practice labs, `doctor`,
  `lesson`, missions, practice, reference, settings, embedded terminal.
