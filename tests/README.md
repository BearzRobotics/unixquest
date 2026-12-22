# Tests

Verified DKSH tests live here. See docs/TESTING.md.

| Path | What it covers | How to run |
| --- | --- | --- |
| content.test.dksh | content loader and shipped-lesson lint: schema, paths, modes, fixtures, pack graph, malformed and oversize input | `dksh --test tests/content.test.dksh` |
| run-tests.sh | runs every suite below plus the probes; exit 0 only if all pass | `tests/run-tests.sh` |
| progress.test.dksh | progress store: schema validation, atomic save, lock and stale lock, concurrent writers, XP once, reset with backup | `dksh --test tests/progress.test.dksh` |
| library.test.dksh | discovery, learning-path index, ordering, next lesson, hints | `dksh --test tests/library.test.dksh` |
| engine.test.dksh | lesson state machine, validator and backend contract using the fake backend only (permissions-001 end to end) | `dksh --test tests/engine.test.dksh` |
| tui.test.dksh | menu flows with a scripted UI and the fake backend | `dksh --test tests/tui.test.dksh` |
| markdown.test.dksh | the lesson reader: marks removed, paragraphs joined, code kept, no terminal codes can come from lesson text | `dksh --test tests/markdown.test.dksh` |
| highlight.test.dksh | colour for shell commands, dksh and TOML in lessons; no terminal code can come through lesson text | `dksh --test tests/highlight.test.dksh` |
| tui-pty.test.dksh | the real menu on a pseudo-terminal: a hint stays on screen until dismissed (skipped without `script`) | `dksh --test tests/tui-pty.test.dksh` |
| settings.test.dksh | settings file: defaults, validation, atomic save, a bad file is moved aside | `dksh --test tests/settings.test.dksh` |
| reference.test.dksh | the Reference: terms read from the lessons, search, escape-safe pages | `dksh --test tests/reference.test.dksh` |
| bwrap.test.dksh | bubblewrap probe refusals with a fake host, flag checks, and one real probe of this machine (skipped without bwrap) | `dksh --test tests/bwrap.test.dksh` |
| bwrap-labs.test.dksh | lab folders with canary files outside the labs root: hostile fixtures, symlinked root and lab folders, forged ids, hostile leftovers on close, pid-reuse and crashed-owner recovery, one real bubblewrap round trip (skipped without bwrap). `bwrap-worker.dksh` is its helper | `dksh --test tests/bwrap-labs.test.dksh` |
| bwrap-inspect.test.dksh | `inspect` and `reset` with real bubblewrap: links, FIFOs, huge/binary/unreadable files, impersonation, forged requests, injected failures; the sandbox arguments | `dksh --test tests/bwrap-inspect.test.dksh` |
| bwrap-engine.test.dksh | the real engine and validator on permissions-001 with the real backend; the learner is a fixed script run in a real sandbox | `dksh --test tests/bwrap-engine.test.dksh` |
| validator-v2.test.dksh | the four schema 2 checks (`dir_exists`, `dir_mode`, `file_absent`, `symlink_target`) against the fake backend: links, loops, special files, hostile link text, failed inspections | `dksh --test tests/validator-v2.test.dksh` |
| bwrap-engine-v2.test.dksh | organize-001, dirs-001 and links-001 end to end with the real backend: doing nothing, wrong attempts, the solution, reset, a planted link | `dksh --test tests/bwrap-engine-v2.test.dksh` |
| validator-v3.test.dksh | the schema 3 checks (`script_syntax`, `script_run`) against the fake backend: exact comparison, failing cases, timeouts, escaped learner output, errors never pass | `dksh --test tests/validator-v3.test.dksh` |
| bwrap-judge.test.dksh | the real judge sandbox: output, arguments, stdin, status, copy-on-run, timeouts, output caps, hostile scripts (host canary, network, fork bomb, background process, huge files) | `dksh --test tests/bwrap-judge.test.dksh` |
| bwrap-shell.test.dksh | `interactive` with an injected host: refusals, the exact command line, outcome classification, forged status files, terminal restored on every path, limit wrapper fails closed | `dksh --test tests/bwrap-shell.test.dksh` |
| bwrap-shell-pty.test.dksh | the real shell on a real pseudo-terminal (needs `script` from util-linux): normal exit, Ctrl-C, a wrecked terminal, the sandbox's view of the world, background processes, a keystroke-injection attempt, the first lesson end to end through `bin/unixquest`, and permissions-001 end to end with bash and with dksh, a wrong first attempt, and a restart that keeps completion. Slow (about five minutes). `pty-drive.sh` pins bash as the shell `script` uses, because `dksh -c` would otherwise stay as a parent and die on Ctrl-C. Helpers: `bwrap-shell-helper.dksh`, `pty-drive.sh` | `dksh --test tests/bwrap-shell-pty.test.dksh` |
| cli.test.dksh | command line: help/version, usage errors and statuses, validate-content on valid, invalid and hostile input, unavailable commands | `dksh --test tests/cli.test.dksh` |
| verify-solutions.dksh | development aid: starting states fail, solutions pass with bash and dksh inside a throwaway bubblewrap sandbox, wrong attempts are rejected, all lessons covered. Bash solutions are plain files under `tests/solutions/`, and a wrong attempt is the same file with one piece of text swapped (the run stops if that text is not in the file) | `dksh tests/verify-solutions.dksh [lesson-id ...]` |
| verify-transcripts.dksh | development aid: runs every ```console block in lesson.md/solution.md in a throwaway bubblewrap workspace per listed shell and compares the printed screen exactly | `dksh tests/verify-transcripts.dksh [lesson-id ...]` |
| lablib.dksh | shared helper (workspace + sandbox runner) for the two verifiers | imported, not run |
| probes/ | runtime capability probes recorded in docs/DKSH-COMPATIBILITY.md | `tests/probes/run-all.sh` |

Tests use temp directories and parsed data only. No lab or host command from
lesson content is executed.

First integration case: permissions-001.

- Initial state: note.txt with mode 0644; secret.txt absent -> fail.
- Copy only (with mode explicitly set 0644) -> first two checks pass, mode fails.
- Change to 0600 -> all pass.
- Change content with mode 0600 -> contents fail.
- Replace with symlink -> regular-file checks fail or infrastructure error.
- Alternate symbolic chmod -> pass.
- Reset -> starting state; saved completion stays.
- Restart application -> completion retained; repeat -> no duplicate XP.
