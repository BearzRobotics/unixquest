# Roadmap

These are proposed feature milestones, not release dates. Current target: 0.1.0.
Advance only after satisfying the acceptance tests. Do not equate version numbers
with completed implementation.

| Release | Deliverable | Gate |
| --- | --- | --- |
| 0.1.0 | Interpreter compatibility probes, content parser, menu, mock progress and backend contract | parse fixture; reject malformed packs; keyboard navigation; no host lab execution |
| 0.2.0 | First real isolated filesystem lab, Bash/DKSH selection and result validation | run permissions-001 end-to-end on each supported shell; safe reset, cleanup and persistent completion |
| 0.3.0 | Unix basics, coreutils and text processing | tested tasks covering outcomes and failure feedback |
| 0.4.0 | Bash/DKSH scripting tracks, editors, debugging and pipelines | verify real scripts and syntax against supported versions. In progress, not complete: the design in docs/SCRIPT-VALIDATION-PROPOSAL.md is approved and implemented (schema 3, the `judge` operation); the DKSH track (dksh-001 to dksh-008, 010, 011) and the Bash track (bash-001 to bash-009) are written and verified on the development machine; the lesson on `dksh --test` (dksh-009) is built with a mutation check (schema 4); one editor lesson (editor-001, the `edit` editor) and one pipelines lesson (pipelines-001) exist, while `nano`, `vim` and `vi` lessons do not; the suite has run on the development machine and on FenrirOS (dksh alpha.5 and alpha.6), not yet on a second distro or other Bash versions |
| 0.5.0 | Campaigns, XP, achievements, missions and practice | no duplicate XP, optional hints, reproducible mission variants. In progress, not complete: ranks and achievements (derived from progress, no stored state, no XP), the Practice menu and the Missions menu with mission-001 to mission-003 are implemented and tested; mission variants (seeded fixtures), exams and unlocking advanced content by milestones are not |
| 0.6.0 | Rootless container labs; users, permissions, packages and services where supported | capability gates, no host privileges, profile-specific tests |
| 0.7.0 | Networking and security training | isolated topology; no host network; controlled failure scenarios |
| 0.8.0 | QEMU labs; storage, kernel, init and boot recovery | no host disks; disposable overlays; guest recovery/reset tests |
| 0.9.0 | Pack authoring, import, lint, localization foundations and profile expansion | hostile pack tests; version checks; no implicit code trust |
| 1.0.0 | Coherent beginner-to-admin track, exams, packaging and accessible docs | complete offline acceptance run and documented supported matrix |

## First implementation session

1. Inventory DKSH version, modules and available terminal/PTY facilities.
2. Probe TOML parsing, safe argument invocation, file I/O and atomic writes.
3. Record verified APIs in docs/DKSH-COMPATIBILITY.md.
4. Implement schema-v1 parsing with tests using the bundled fixture.
5. Build a menu and lesson reader; keep lab launch disabled until the sandbox
   is independently demonstrated. Design backend injection so unit tests can
   use a fake backend without executing commands.
6. Report results and prioritize the first vertical slice rather than building
   multiple disconnected screens.
