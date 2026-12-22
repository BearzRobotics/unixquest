# Lab backend contract

Status: **implemented as a contract and two test/refusal backends**
(`src/backend.dksh`). No backend that runs real commands exists yet. The planned
bubblewrap backend must satisfy this page and docs/SANDBOX-SECURITY.md.

The engine (`src/engine.dksh`) is the only caller. A backend is any dksh object
with the eight operations below. Presentation code never calls a backend.

## Result

Every operation returns `{status, diagnostics, lab, data}`:

| Field | Meaning |
| --- | --- |
| status | `ok`, `unavailable`, `invalid` or `error` |
| diagnostics | array of short human-readable strings; never raw host paths, secrets or output of untrusted commands |
| lab | an opaque lab id string, or null. Callers must not parse it, build paths from it or reuse it after `close` |
| data | operation-specific map, or null |

- `unavailable`: a needed protection or capability is missing. The caller must
  refuse to continue and must **not** fall back to running on the host.
- `invalid`: the request broke a rule (unsafe path, network or root requested,
  unknown lab or shell). Nothing was changed.
- `error`: the backend failed. The engine closes the lab and moves to `error`.

## Operations

| Operation | Purpose | Notes |
| --- | --- | --- |
| probe() | Can this backend run labs here? | Returns `ok` with facts (`backend`, `shells`), or `unavailable` with the reason |
| create(spec) | Make an empty isolated lab | spec is `{profile, network: false, root: false}`. A backend refuses `network` or `root` true in v1 |
| setup(lab, fixtures) | Put starting files in the lab | fixtures are files `{path, mode, content}` or, for schema 2 lessons, starting folders `{path, mode, kind: "dir"}` (no content), supplied by the engine. The backend validates every path again and never receives a host path |
| interactive(lab, shell) | Give the learner a shell in the lab | Returns when the shell ends. `shell` is `bash` or `dksh`. Data on success: `{ended, code}` with `ended` one of `exit`, `interrupted` (Ctrl-C) or `killed` (time, memory or an outside kill). `unavailable` without a terminal. The lab and its files survive every ending; the learner may call it again |
| inspect(lab, request) | Read-only facts for validation | `{op: "stat", path}` gives `{kind, perms, size}` with kind `none`, `file`, `dir`, `link` or `other`; `{op: "read", path}` gives `{content}` for a regular, UTF-8 text file of at most 64 KiB; `{op: "readlink", path}` gives `{kind: "link", link: TEXT}` with the stored text of a symbolic link (never resolved or opened; at most 4096 bytes of UTF-8, otherwise an error), `{kind: K}` for anything else that exists, or `{kind: "none"}`. It never follows links out of the lab and never decides pass or fail. A read that cannot be answered because of the learner's own file (missing, not a regular file, too large, not text, unreadable) returns status `invalid` with `data.file = true`: the validator treats that, and only that, as a failed answer. Every other `invalid` or `error` stops validation and completion (an infrastructure problem, never a pass) |
| judge(lab, request) | Run, syntax-check or (dksh only) test one learner script for a schema 3 or 4 check | `{mode: "run"|"syntax"|"test", shell: "bash"|"dksh", path, args, stdin, timeout_seconds, overlay}`. Mode `test` runs `dksh --test path`; `overlay` is at most 2 files `{path, text}` (safe relative paths, at most 16 KiB each, trusted lesson data) written over the sandbox copy before the run, replacing anything of the learner's at that path, links included. Overlays are refused in the other modes. The script runs in a fresh sandbox on a size-limited copy of the workspace, with no network and tighter limits than a lab; nothing it does reaches the lab. Data: `{code, stdout, stderr, timedOut, tooMuch, notText}`. It reports facts only; pass or fail is decided in `src/validator.dksh`. A sandbox that cannot run is `error` or `unavailable`, never a host fallback |
| reset(lab) | Return the lab to the state after `setup` | Everything else in the workspace is deleted. Saved progress is not touched. If it fails the workspace is left empty and the lab counts as not set up; `reset` can be retried |
| close(lab) | Dispose the lab | Idempotent; an unknown lab is not an error |
| recover_orphans() | Dispose labs whose owning run is gone | Returns `{recovered: [lab ids]}`. Safe to call at start-up |

## Rules every backend must keep

1. No arbitrary host paths and no raw privileged commands in the interface.
2. Treat fixture names, contents, shell output and everything a learner does as
   untrusted. Keep the controller and validation policy outside learner-writable
   paths.
3. Missing protection means `unavailable`. Never substitute a weaker mode.
4. Cleanup on every path: failure, cancel, signal. Anything left behind must be
   discoverable by `recover_orphans`.
5. Validation policy lives in `src/validator.dksh`, not in the backend. The
   backend only reports facts.

## Backends today

| Backend | Behaviour |
| --- | --- |
| UnavailableBackend | Refuses everything: `probe`, `create` and the rest say `unavailable` ("no isolation backend is available in this build"). Not used by the menu any more; kept for tests and for builds with no backend |
| BwrapBackend (src/bwrap.dksh) | The default backend of the menu. Every operation works (see docs/BACKEND-BWRAP.md). `probe` runs a self-test in the sandbox and refuses unless every protection is observed; `create` runs it once and refuses if it failed |
| FakeBackend | In memory, for tests only. Runs no process and touches nothing on the host. It has `sim*` helpers that stand in for what a learner would do, and `breakNext(op)` to test failure paths |

An embedded terminal needs a pty from dksh; see docs/DKSH-COMPATIBILITY.md.
It would be an additional capability of `interactive`, not a change to this
contract.
