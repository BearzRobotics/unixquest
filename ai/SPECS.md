# Product specification

Status: proposed v0.1.0 design; requirements are not implemented.

## Mission

Teach Unix/Linux from first terminal use through real administrative and
troubleshooting competence. Make unixquest useful to a new learner and to an
experienced operator who wants focused practice. The main application runs on
Linux initially, with portability designed in; broader host support is later.

## Product contract

- Offline-first single-user TUI; no network required for installed material
  and lab images. Optional package/image acquisition is explicit and separate.
- Menus: continue, learning paths, missions, practice, progress, reference,
  settings, quit. Campaigns, exams and alternate profiles are staged additions.
- Each lesson: objectives, explanation, examples, workspace, hints, validation,
  feedback, solution and prerequisites.
- Real interactive shells through a PTY where supported; full-screen lab mode
  is an acceptable initial implementation. Embedded terminal is a later option.
- A validation pass inspects actual results. Allow alternative correct command
  sequences. Technique-specific exercises may explicitly require method evidence.
- Retain progress across sessions. Learners can repeat/reset labs without losing
  completed lessons, and reset progress separately with confirmation.
- Avoid time pressure for mandatory learning; no XP loss for experimentation.

## Architecture

```text
TUI / CLI
    |
lesson + campaign engine ---- content loader (schema, dependencies)
    |                         progress store (local)
    +--- lab controller ----- backend adapters
    |                           | bubblewrap / Podman / QEMU
    +--- validator ----------- isolated read-only state inspection
```

| Module (proposed) | Responsibility |
| --- | --- |
| main | startup, configuration, capability probes |
| tui | layout, key map, help, accessible fallback |
| curriculum | discovery, parsing, IDs, prerequisites |
| engine | lesson state machine, objectives, hints |
| terminal | PTY or full-screen handoff, resize, restoration |
| sandbox | lifecycle and enforceable capability policy |
| validator | structured objective checks and feedback |
| progress | atomic state writes, schema migration, mastery |
| achievements | XP, ranks and unlocks; later milestones |

For module filenames and APIs, first verify actual DKSH module conventions.

### Lab lifecycle

Select lesson -> resolve requirements -> create isolated lab -> initialize
fixtures -> launch selected shell -> validate -> award completion -> persist
progress -> dispose. Cancel and error paths must also dispose or mark
recoverable orphaned resources. Missing protection means refuse to launch.

Backend interface (conceptual, not DKSH syntax):
probe, create, setup, interactive, inspect, reset, close, recover_orphans.
Return a structured result with status, diagnostics, and opaque lab ID.
Do not expose arbitrary host paths or raw privileged commands through the interface.

### UI

Aim for 80x24 usability; responsive stacked views at smaller sizes. Clearly
label the current shell, environment profile and lesson. Suggested shortcuts:
F1 help, F2 hint, F3 reference, F5 reset with confirmation, F6 validate,
F10 exit. In embedded terminal mode, document how to return to TUI without
intercepting normal shell input. Provide text labels in addition to color,
no-color mode, nonanimated mode, line-oriented alternative and readable errors.
Support curses/terminal libraries only after verifying DKSH capability.
Never invent PTY emulation using simple line-by-line shell execution.

### Data

Content schema: docs/LESSON-FORMAT.md. Version every persisted format.
Use XDG base-directory conventions: config in XDG_CONFIG_HOME/unixquest,
data in XDG_DATA_HOME/unixquest, state in XDG_STATE_HOME/unixquest,
cache in XDG_CACHE_HOME/unixquest (standard defaults if unset).
Store progress per stable lesson ID and revision; no command history by default.
Write progress atomically, lock against concurrent modification, back up prior
schema before migration. Never deserialize executable data from progress.

### CLI proposal (not implemented)

```
unixquest                     # interactive menu
unixquest --help
unixquest --version
unixquest doctor              # inspect capabilities, no modifications
unixquest list [--path PATH]
unixquest lesson ID [--shell bash|dksh]
unixquest validate-content PATH
unixquest progress
```

Exit statuses: 0 successful operation, 1 runtime/validation failure,
2 invalid CLI usage, 3 unavailable requirement. Define exact subcommand
semantics and test them before exposing the interface.

## Acceptance

A beginner can read the example, use real commands in a disposable workspace,
receive actionable validation for both correct and incorrect results, reset
safely, complete the lesson and retain progress after restarting. All of this
must work offline from a prepared installation. See roadmap for staged scope.
