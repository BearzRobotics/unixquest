# DKSH source

Modules are added one at a time after the runtime is probed (see
docs/DKSH-COMPATIBILITY.md). The UI, lesson engine, state store, validator
policy and sandbox adapters stay independent; see docs/ARCHITECTURE.md.

| File | Status | Purpose |
| --- | --- | --- |
| content.dksh | implemented | Schema v1 and v2 manifest validation, lesson directory loading, pack checks. Parses and validates only. |
| progress.dksh | implemented | Versioned JSON progress store: atomic writes, lock, XP once per lesson. |
| library.dksh | implemented | Valid lessons under a content root, learning-path order, hints, next lesson. |
| validator.dksh | implemented | Trusted pass/fail/error policy over read-only lab inspection. |
| engine.dksh | implemented | Lesson state machine and lab lifecycle against a backend. |
| backend.dksh | implemented | Backend contract; UnavailableBackend (refuses everything) and FakeBackend (tests). |
| bwrap.dksh | partly | Bubblewrap backend: `probe` with a live self-test, lab folders (`create`, `setup`, `inspect`, `reset`, `interactive`, `close`, `recover_orphans`). The default backend of the menu. |
| inspector.dksh | implemented | Trusted script that runs inside the inspection sandbox and reports one fact about one workspace path. Not a command. |
| tui.dksh | implemented | The menu, over a small Ui object so tests can script it. |
| cli.dksh | implemented | Argument handling and commands (`list`, `progress`, `validate-content`, menu). |
| display.dksh | implemented | Makes untrusted text safe to display. |
| version.dksh | implemented | The version string. |

Run all checks with `tests/run-tests.sh`.
