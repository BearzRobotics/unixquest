# unixquest

A free, offline-first, gamified Unix/Linux trainer written primarily in the
DKSH scripting language. Learn through real terminal tasks, progressive lessons,
disposable laboratories, realistic troubleshooting and practical examinations.

**Real commands. Real environments. Real problems. Protect the host.**

## Status

Early development; there is no installer. To package it, with the full list of programs it
uses, see [docs/PACKAGING.md](docs/PACKAGING.md). What exists today:

- A menu (`bin/unixquest`) to follow learning paths, read lessons, get hints one
  at a time, see solutions, practise in a disposable **practice lab**, and view
  or erase progress. Progress is saved in a versioned file under
  `XDG_DATA_HOME/unixquest`.
- The practice lab runs a real `bash` or `dksh` shell inside a bubblewrap
  sandbox (Linux, no sudo needed): no network, no host files, a clean
  environment, resource limits, and only the lab folder writable. Your work is
  checked by looking at the files you made. It refuses to start, with the reason,
  if bubblewrap or a protection is missing; it never falls back to your own
  system. **Known limits of this first version:** the shell is handed your real
  terminal, so there is no job control (`fg`, `bg`, Ctrl-Z) and **Ctrl-C leaves
  the lab shell** and returns you to the menu (your files are kept); the
  shell's output is not filtered, so lessons that are not built in ask you to
  confirm first; the lab can start at most about 512 more processes than you
  already have running (no sudo needed). See docs/BACKEND-BWRAP.md.
- `unixquest list`, `unixquest progress` and `unixquest validate-content PATH`
  (see docs/manpages/unixquest.md).
- A lesson engine, validator and backend contract (docs/BACKEND-CONTRACT.md),
  tested against a fake backend and against the real bubblewrap backend.
- 73 draft lessons under `curriculum/`: fundamentals, text tools, regular expressions, Bash and DKSH
  scripting, missions, C, Make and systems programming.
- Test and verification scripts under `tests/` (run all with
  `tests/run-tests.sh`), and a record of what has been
  verified about dksh in docs/DKSH-COMPATIBILITY.md.

Draft means the lessons validate, their solutions pass in a throwaway sandbox
that the test scripts build, and the first lesson completes through the real
menu in an automated test; no human learner has tried them.

## Design goals

- Keyboard-driven, accessible, themeable terminal UI.
- Begin with Unix basics and core utilities; progress to shell programming,
  administration, networking, storage, security and recovery.
- Teach Bash and DKSH as separate shell tracks, with portable concepts shared.
- Assess results, not the student's exact command, unless a lesson requires it.
- Offline operation, local progress, no accounts, telemetry or AI dependency.
- Disposable environments and explicit trust boundaries for every exercise.
- Community-authored, versioned curriculum; distribution-specific profiles
  including FenrirOS, without requiring FenrirOS on the host.

## Getting started (development)

1. Install or locate a working DKSH interpreter for the target platform.
2. Check its version and inspect the relevant upstream documentation/source.
   The minimum is dksh 0.16.0-alpha.6 (`bin/unixquest` checks it with
   `sys.requires`); the code itself is also tested on alpha.5.
3. Read [ai/SPECS.md](ai/SPECS.md) and [docs/ROADMAP.md](docs/ROADMAP.md).
4. Implement the first milestone, then demonstrate the sample lesson in an
   isolated environment before adding more content.

Development instructions for Claude Code are in CLAUDE.md; other coding agents
start at AGENTS.md. Both point to the canonical files in ai/.

## Layout

| Directory | Purpose |
| --- | --- |
| ai/ | Agent, product and documentation requirements |
| bin/ | Command-line launcher (`unixquest`) |
| src/ | DKSH application modules |
| curriculum/ | Versioned instructional content and fixtures |
| campaigns/ | Storylines and mission graphs |
| environments/ | Isolation backend implementations |
| themes/ | Theme definitions |
| tests/ | Automated and interactive verification |
| docs/ | Curriculum, schemas, operations and reference manuals |

## License

GNU General Public License, version 2 only (SPDX: GPL-2.0-only).
The project's original source code and bundled authored content are licensed
under GPL-2.0-only. See [LICENSE](LICENSE). Separately licensed dependencies and
third-party material retain their licenses and must be documented.
