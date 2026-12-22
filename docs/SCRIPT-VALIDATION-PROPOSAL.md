# Script validation (milestone 0.4.0): proposal

Status: **approved 2026-12-21 (decisions at the end); implementation in progress.**
Schema 1 and 2 stay valid and unchanged. Check the CHANGELOG for what exists.

## Why

Milestone 0.4.0 teaches scripting in Bash and DKSH. The learner writes a script
file, and the only honest way to check it is to run it. The existing checks only
look at files and folders, so they cannot say "this script prints the right thing".

AGENTS.md says no executable third-party validation hooks until their execution and
trust model is approved. This page proposes a model that **needs no author-supplied
code at all**, so that rule stays intact.

## The idea in one paragraph

The lesson author writes **data**: which script to run, what arguments and standard
input to give it, and what output and exit status to expect. The controller, which
is trusted code in `src/`, runs the learner's script in a **fresh, tighter sandbox**
and compares the results itself. The author never supplies a program, a shell
snippet, a regex or an expression. The learner's script is untrusted, exactly as
their typed commands already are.

```text
lesson.toml (data only)             controller (trusted, src/)
  [[objectives]] check =              1. snapshot workspace (copy)
   { type="script_run", ... }  --->   2. start judge sandbox (no net, limits)
                                      3. run:  SHELL  SCRIPT  ARGS  < STDIN
                                      4. read stdout, stderr, status, time
                                      5. compare with the expected data
                                      6. report pass / fail / error
```

Screen-reader description: the lesson file only lists inputs and expected results;
the controller makes a copy of the learner's workspace, runs the script inside a
separate locked-down sandbox, and compares what came out with what the lesson
expects.

## Proposed schema 3 additions

All of this needs `schema_version = 3`. v1 and v2 manifests that use it are
rejected, exactly as v2 features are rejected in v1.

| check.type | Required fields | Optional fields | Success |
| --- | --- | --- | --- |
| `script_syntax` | `path`, `shell` | none | the file is a regular file and `bash -n` or `dksh -n` accepts it. Nothing is executed |
| `script_run` | `path`, `shell`, `cases` | `executable` | every case passes (below) |

`shell` is `bash` or `dksh`. `cases` is a list of at most 8 tables:

```toml
check = { type = "script_run", path = "greet.sh", shell = "bash", cases = [
  { args = ["Ada"],  stdin = "",        stdout = "Hello, Ada!\n", status = 0, timeout_seconds = 5 },
  { args = [],       stdin = "",        stdout = "",              status = 2 },
] }
```

Case fields: `args` (up to 8 strings of at most 256 bytes), `stdin` (string, at most
4 KiB), `stdout` (exact expected text, at most 4 KiB), `status` (0 to 255). Optional
`stderr_empty = true`. Matching is **exact bytes**; there are no patterns. Where
the lesson cannot predict the output exactly, it must be redesigned so it can
(sorted output, fixed input). A `files` list in a case may name workspace-relative
files whose content is compared after the run, using the same safe, no-follow reads
as `file_contents`.

Not proposed: author code of any kind, regular expressions, "contains" matching,
host paths, environment variables set by the author, network, or a way to run
anything except the learner's named file under the chosen shell.

## Running safely

1. **Separate judge sandbox.** Not the learner's live lab. The controller copies
   the workspace into a fresh bubblewrap sandbox using the same hardening as labs
   (no network, no host files, clean environment, `--disable-userns`, read-only
   system) and removes it afterwards. A script that damages its sandbox, or leaves
   a background process, cannot affect the learner's workspace or the next case.
2. **Each case gets a fresh copy.** Case 2 cannot depend on what case 1 wrote.
3. **Hard limits.** Wall time 5 seconds per case, CPU time, memory, process count,
   file size and output size (output is read up to 64 KiB, then the run is killed
   and the case fails as "too much output"). The existing limit wrapper is reused.
   A timeout is a **fail** with a clear message, not an infrastructure error,
   because an infinite loop is a learner mistake.
4. **Never run on the host.** If the judge sandbox cannot start, the result is
   `error` and nothing is judged. Same rule as labs: no fallback.
5. **Argv, never a command string.** The controller builds
   `[shell, "--", path] + args`; the script path is checked by the same safe-path
   rules and is never put into a shell command line.
6. **Output is untrusted.** What the script printed is compared and, when shown to
   the learner as a diff, passes through the same terminal-escape filter as the
   rest of the UI. It is never interpreted by the host.
7. **Which `shell` runs it** is the interpreter inside the sandbox, not the host's
   login shell (the FenrirOS Ctrl-C problem was exactly this confusion).
8. **Determinism.** Fixed `PATH`, `LANG=C`, fixed umask 022, `TERM=dumb`, and
   empty standard input for any case that gives none.

## What is tested before it ships

All with throwaway directories and harmless canaries.

- Correct script passes; wrong output, wrong status and wrong stderr fail with a
  message that says what differed, with the learner's output escaped.
- Hostile scripts: infinite loop, fork bomb, huge output, huge file, reading a host
  canary, writing outside the workspace, `kill -9 -1`, a background process that
  outlives the run, trying the network, touching the controller's files, printing
  terminal escape sequences, never closing stdout, reading stdin when none is given.
- A script that is a symbolic link to a host file, a FIFO, an oversized file, a
  non-UTF-8 name or a script replaced between `script_syntax` and `script_run`.
- Both shells on the local machine and FenrirOS; a missing interpreter is `error`.
- Mutation checks on the comparison and on each limit.

## Alternatives considered

| Option | Why not |
| --- | --- |
| Author-supplied validator script run by the controller | Executable third-party code. Needs a trust, signature and review model, which is the thing AGENTS.md forbids until approved. Deferred to milestone 0.9.0 (pack authoring) |
| Run the script in the learner's live lab | The script could damage the lab the learner is still using, or leave processes behind. Reset would be needed after every check |
| Only `bash -n` / `dksh -n` | Syntax says nothing about correctness. Kept as the `script_syntax` check, as a first, safe step |
| Substring or regex matching | Easy to pass by printing everything, and a regex engine is a new attack and bug surface |
| Run on the host with a timeout | Breaks the rule that all practice execution is inside a lab |

## Costs and limits

- Exact matching makes some lessons harder to write. That is deliberate.
- Each case starts a sandbox, so a check takes a fraction of a second per case.
- Judging cannot see what the learner did *while writing*, only the result. Lessons
  that must require a technique (for example using a loop) can only be nudged by
  the task text, not enforced.
- Linux only, like the rest of the backend. Needs `bwrap`, which `unixquest doctor`
  already checks.

## Decisions (maintainer, 2026-12-21)

1. **Data-only model approved.** No author code in schema 3. Executable author
   validators wait for the 0.9.0 trust design.
2. **Limits approved for now:** 8 cases, 4 KiB stdin/stdout, 64 KiB output cap.
3. **Exact match only.**
4. **A timeout is a failed answer**, but the time allowed depends on the task: a
   case may set `timeout_seconds` (integer 1 to 30; default 5). The hard cap of 30
   keeps a check from hanging the menu.
5. **Order and shape:** DKSH lessons come first, to promote the project's own
   shell. Bash and DKSH are different languages, so each gets its own lessons
   (separate lesson ids, `shells = ["dksh"]` or `["bash"]`), never one lesson
   that tries to teach both. The `shell` field of a check must match the lesson.

Implementation status (2026-12-21): the backend `judge` operation, schema 3
(`script_syntax`, `script_run`), the validator and their tests exist; the `files`
list of a case is not implemented; the first lesson, dksh-001, exists. Work order was: backend `judge` operation and limits, the two checks, hostile-script
tests, then the first scripting lessons (DKSH track first).

## A lesson on testing (dksh-009): option 1 chosen and built

Status: **decided 2026-12-21 (the user left the choice to the implementer; option 1 was
recommended) and implemented**: schema 4 `script_tests`, judge mode `test` with `overlay`,
lesson dksh-009. See docs/LESSON-FORMAT.md ("Schema 4") and docs/BACKEND-CONTRACT.md. The
text below is the original analysis.

The planned lesson would teach `dksh --test`: a file of `test "name" { ... }` blocks
that checks a script's functions. The difficulty is validation. The judge runs a
learner's script with `dksh FILE`, so it cannot run a learner's test file, and a test
file that always passes proves nothing. Options:

1. **Mutation check (recommended).** Add a judge mode `test` that runs `dksh --test FILE`
   in the same throwaway sandbox. A new check type (schema 4) names a learner test file
   and a list of versions of the code under test: the correct one must pass the learner's
   tests and each deliberately broken one must fail them. That measures what a test is
   for, finding bugs, and stays data-only. The broken versions must be supplied at
   judging time from the lesson folder and never be visible in the lab, or the lesson
   can be solved by reading them. That is a new capability of the backend `judge`
   operation (extra read-only files), so it changes the contract in
   docs/BACKEND-CONTRACT.md.
2. **Output only.** The learner writes a script that runs its own checks and prints
   `ok` or `FAIL` lines, judged by `script_run` as now. No new capability, but it
   teaches a homemade runner and not `dksh --test`.
3. **Leave it out.** Say in the debugging lesson that `dksh --test` exists and point to
   DKSH's own help.

Nothing is implemented for any of these. Until one is chosen, the DKSH track runs
dksh-008 to dksh-010 with a gap at 009.
