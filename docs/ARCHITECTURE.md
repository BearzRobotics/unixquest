# Architecture notes

The engine does not depend on a particular TUI renderer. The CLI and TUI
invoke the same lesson state machine and capability checks. No direct lab
execution from presentation code.

```text
                       +----------------+
                       | progress store |
                       +-------^--------+
                               |
 menu / reference -----> lesson engine <----- validated lesson pack
                               |
                         lab controller
                               |
                 +-------------+-------------+
                 |             |             |
            bubblewrap       Podman         QEMU
                 |             |             |
                 +------- isolated lab ------+
                          shell / files
```

Suggested states: selected, preparing, ready, running, checking, completed,
closing, disposed, error. The engine owns transitions. Backend retains opaque
lab handles and does not accept arbitrary externally supplied host paths.
A validator receives a lesson's approved checks and lab handle, not a raw shell
string. Progress only records completion after successful check results; reset
does not mutate prior completion. Store a lesson revision and achievement
evidence with completion; a changed revision can require refresher validation
without re-awarding XP.

Configuration and theming are data, not scripts. Start with a built-in theme.
Do not implement an extensive toolkit until terminal and DKSH interfaces are
verified. Full-screen isolated shells with a return-to-menu flow provide a
minimal real-world interaction model.

See ai/SPECS.md for contracts, LESSON-FORMAT.md for authoring and
SANDBOX-SECURITY.md for the enforceable isolation policy.

## What is implemented (0.1.0 work in progress)

| Module | File | State |
| --- | --- | --- |
| content loader and checker | src/content.dksh | implemented, tested |
| progress store | src/progress.dksh | implemented, tested |
| lesson library, learning paths | src/library.dksh | implemented, tested |
| validator | src/validator.dksh | implemented, tested against the fake backend |
| lesson engine (state machine) | src/engine.dksh | implemented, tested against the fake backend |
| backend contract, Unavailable and Fake backends | src/backend.dksh | implemented; see docs/BACKEND-CONTRACT.md |
| menu | src/tui.dksh | implemented; practice labs refuse because no real backend exists |
| command line | src/cli.dksh, bin/unixquest | `list`, `progress`, `validate-content`, menu |
| display safety | src/display.dksh | implemented |

Lesson states as implemented: selected, preparing, ready, running, checking,
completed, error, closing, disposed. Allowed moves are a table in the engine;
anything else is refused. Completion is written only after every objective
passes, and an inspection error never counts as a pass.

Progress store: one JSON file, `progress.json`, in `XDG_DATA_HOME/unixquest`
(default `~/.local/share/unixquest`), schema 1. Written atomically (temporary
file, then rename) under a lock directory created with `mkdir`; a lock whose
owner process is gone is removed (Linux, via /proc). No fsync is available from
dksh, so a power cut right after a save can lose that save, but the file is
never left half-written. An unreadable or newer-schema file is reported and
never overwritten. XP is awarded once per lesson id; a lesson whose revision
rose since completion shows as "review" and does not pay XP again. Erasing all
progress keeps the old file as `progress.json.bak-STAMP`. When a schema 2
appears, migration must back up first (not needed yet).

The bubblewrap backend (src/bwrap.dksh) implements every operation and is the menu's default backend; see docs/BACKEND-BWRAP.md.
