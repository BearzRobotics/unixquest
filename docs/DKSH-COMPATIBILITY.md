# DKSH compatibility record

Status: first probe pass. Only rows marked **verified** were run against the
installed interpreter; **documented** rows come from the upstream docs and
source and still need a probe before the code relies on them.

Update 2026-12-21: the installed dksh on the development machine is now
`0.16.0-alpha.6` (it has `sys.requires`, `sys.version`, the `pty` group and
`term.writeRaw`). The full local suite passes on it (578 transcript checks, 0
failures). The FenrirOS test machine still has alpha.5, so the code must keep
working on both until the minimum is raised on purpose; nothing in unixquest uses
the alpha.6-only functions yet. The text below was measured on alpha.5 unless it
says otherwise.

Decision 2026-12-21: the minimum supported dksh is `0.16.0-alpha.6`. `bin/unixquest`
calls `sys.requires("0.16.0-alpha.6")`; on alpha.5 the launcher catches the missing
`sys.requires`, prints "unixquest needs dksh 0.16.0-alpha.6 or newer" and exits with status 3
(checked on the FenrirOS machine, which has alpha.5; the product itself needs alpha.6 there). The library
modules under `src/` still avoid alpha.6-only functions, so the test suites keep
running on alpha.5 (the FenrirOS machine).

Update 2026-12-21 (later): the full suite (`tests/run-tests.sh`) also passes on the FenrirOS
test machine (Linux with SELinux, musl, Bash 5.3.0, bubblewrap 0.13.1) with the
installed alpha.5, and again with the published alpha.6 musl release binary run
from a scratch folder (nothing was installed there): 1029 transcript checks, 0
failures, the real-terminal suite 18 passed. The Bash and DKSH scripting lessons,
the judge sandbox and the Escape change were all part of those runs. Lessons added
afterwards (find-002, pipelines-001, textools-002/003, bash-001 to bash-009) were
checked on alpha.5 there by the solution and transcript checkers.

Tested runtime: `dksh 0.16.0-alpha.5` (`/usr/bin/dksh`), Linux 7.0.0-48-generic,
bubblewrap 0.11.1. The local upstream source at `/stuff/git/dksh` is commit
`29e79be` (`build.zig.zon` version 0.16.0-alpha.5), the same version.
Upstream language reference: `docs/llm.md`, `docs/language.md`,
`docs/advanced-scripting.md`; in a shell, `help NAME` and `help search WORD`.

Probes live in `tests/probes/`; run them all with `tests/probes/run-all.sh`.

| Capability | Status / evidence | Decision / fallback |
| --- | --- | --- |
| Interpreter minimum version | 0.16.0-alpha.5 verified; no older version tested | Declare 0.16.0-alpha.5 as the only supported version for now |
| Module loading | **verified** (`import.dksh`): `import "lib/m" as m` resolves relative to the importing file, from any cwd; non-`pub` names are refused | Use `import "${sys.scriptDir()}/..."` or relative paths |
| Argument-safe process spawn and exit status | **verified** (`argv.dksh`): `@array` spreads one argument per element; runtime data such as `$(touch PWNED)` or `; echo x` is not re-split or evaluated. `capture(...)` returns `out`, `err`, `status` and does not raise (checked with exit 3) | Always build argv as an array and spread it. Never put untrusted text in a double-quoted dksh literal: `"$(...)"` and `${...}` interpolate there (this caught the first draft of the probe) |
| Interactive shell / PTY and signals | Full-screen hand-off **verified** (`tty.dksh`): under a pty a child started as a command sees a tty on stdin and stdout. the installed dksh 0.16.0-alpha.5 has no pty API; a development build has one (see the embedded-terminal section) | Use hand-off. An embedded terminal needs `bwrap --new-session` plus the host terminal, or an approved native helper. Do not emulate a PTY line by line. **Decision (user, 2026-12-20): an embedded terminal is wanted.** Hand-off stays the first implementation; the embedded terminal needs the dksh `pty` group in a released version |
| Terminal raw mode, resize, colors | **documented** and partly verified: `term.isTerminal()`, `term.level()` (`text` in a pipe, `screen` under a pty), `term.screen(fn)` restores the terminal on return, error, exit, SIGINT/TERM/HUP, suspend (not SIGKILL); `term.readKey` reports `"resize"` | Probe `term.screen` interactively before building the TUI. Use `ui.menu`, `ui.confirm` and the other `ui.*` calls, which fall back to plain lines |
| TOML and JSON parsing | **verified** for TOML: `toml.load` read `permissions-001/lesson.toml` (id, objective count, `mode = "0600"`). `json`, `yaml`, `xml`, `ini` and `envfile` are **documented** | Use the built-ins. Unknown-field and type checks stay our job, since the parsers do not enforce a schema |
| File metadata, atomic rename and locking | Rename **verified** (`fs.dksh`: `file.move` leaves no old path). `file.*` has no lock call, and the source exposes none to scripts. `/usr/bin/flock` exists here | Write a temp file in the same directory, then `file.move`. For locking, either an external `flock` (a documented backend requirement) or `file.mkdir` as a lock. Both need a probe; not decided |
| Structured pipelines | **documented**: `\|>` stages (`map`, `where`, `sortBy`, `table`...) | Not needed for 0.1.0. Use plain loops and records |
| FFI or native helper interoperability | **documented**: `ffi` talks to a helper program, `dksh-ffi`. Not probed | Not needed; no native helper is planned |

## Verified while building the store and menu

- `json.stringify/parse/load`, `toml.load/parse/save`, `path.stat` (`perms`,
  `size`, `mtime`), `time.format` with a zone, `time.since`, `time.monotonic`
  and `file.move` (rename) work as documented.
- `ui.menu`, `ui.confirm`, `ui.view` with piped input use numbered lines and
  prompts, return a 0-based index, and say "no input to answer with" on EOF
  (the menu then exits 0). Verified by piping input to `bin/unixquest`.
- File lock: no lock call in dksh. The store uses `mkdir` (no `-p`) through
  the shell, which fails if the directory exists, with the owner pid inside,
  and treats a lock whose `/proc/PID` is gone as stale. Six concurrent writers
  lost no updates (`tests/progress.test.dksh`). Linux only for stale detection;
  pid reuse is a known weakness.
- No fsync. A rename is atomic; a save right before a power cut may be lost.
- A class field or parameter named `ui` hides the built-in group, so the code
  calls it `screen`. `type()` of a function is `fn`. `pub` is not allowed in a
  class body. Double-quoted strings interpolate `$name` and `$(...)`, single
  quotes do not and do not process `\n`.
- `import` paths must be plain strings in a test file; use relative paths.

## Isolation backend (bubblewrap)

`bwrap.dksh` ran bubblewrap from an argv array with `--unshare-all`,
read-only `/usr`, a tmpfs `/tmp`, and no `/home`. Results: exit 0, `/home` is
absent, `id -u` is 1000, and `/proc/net/dev` has only the header lines plus
one interface (loopback), so no external network.

This is not the security gate. docs/SANDBOX-SECURITY.md still requires tests
for host path isolation, resource limits, environment scrubbing, signals and
cleanup. Podman is not installed here (`which podman` fails). `qemu-system-x86_64`
is installed. `script` is available for pty-based tests.

## Embedded terminal: pty and raw output (dksh development build only)

The dksh session built `pty.spawn/read/write/resize/wait/kill/close/ready`,
`term.writeRaw(bytes)` and `term.readBytes` (design: docs/decisions/0008-pty.md
in the dksh repository). They are **not in the installed dksh 0.16.0-alpha.5**
(`help pty` says "nothing about pty"). They exist in a build made from the dksh
working tree at `/stuff/git/dksh/zig-out/bin/dksh`, which also reports
0.16.0-alpha.5, so the version string does not tell the two apart. Nothing in
unixquest may depend on them until a release carries them and the minimum
version is recorded here.

**Verified here** with that development build (`tests/probes/ptyjobs.dksh`;
`run-all.sh` skips it when `help pty` fails): an interactive bash started as
`bwrap --unshare-all --die-with-parent --new-session ... -- setsid -c bash
--norc --noprofile -i` through `pty.spawn(..., {controlling: false})` has job
control (`$-` is `himBHs`), Ctrl-C (`\x03`) stops a foreground `sleep` with
status 130, `exit` ends with status 0, and no bwrap or sleep process was left
over (checked against a baseline taken before). With the default controlling
terminal the shell never reached the prompt in my run, consistent with the dksh
session's report that `setsid -c` is refused ("Operation not permitted"); I did
not capture that error message myself.

**From the dksh session, not verified here:** `pty.read` returns raw,
undecoded bytes, so a UTF-8 character can arrive split across two reads
(documented in `help pty.read`); `term.writeRaw` is one unbuffered write, in
order with the other `term` calls and `print`, and works inside `term.screen`
(documented in `help term.writeRaw`); up to 16 ptys; tested on Linux and three
BSDs, macOS only in CI.

**Decisions (user, 2026-12-20):** an embedded terminal is wanted. First
version: the TUI reserves header and footer lines with a scroll region
(DECSTBM) and passes the child's output through after a filter that strips
sequences able to affect the host (clipboard writes, terminal queries,
hyperlinks; see docs/SANDBOX-SECURITY.md). No screen model in the first
version. Known limits for learners: a full-screen program (`vim`, `less`) or
`clear` can leave the reserved region, so lessons must not require one. A
screen model (for example a libghostty-vt wrapper) stays a possible later
addition and needs approval as a dependency. Hand-off remains the first
implementation and needs no pty.

Still to test before building: that the host terminal honours the scroll
region; which sequences the filter must strip (with harmless canaries); resize;
ordering of `print` against raw writes was documented by dksh but should be
confirmed on a real terminal.

Raw output through a pipe is verified on the installed dksh
(`tests/probes/rawbytes.dksh`): `print(s)` writes a string's bytes unchanged,
including 0xff, NUL and ESC sequences. `term.write` does not (it replaces
control characters).

## Gotchas found

- The type name of a list is `array` (`type([1])`), not `list`.
- `try` is a keyword; it cannot name a variable. A continuation line may not
  start with `&&`. Ranges are `0..n`; there is no `range()`.
- `trap("INT", fn)` is delivered when a child command ends; the built-in `kill`
  inside `capture()` did not reach it in a test, `sh -c 'kill -INT $PPID'` did.
  While a foreground child runs, Ctrl-C reaches dksh and the child together.
- `status(@argv)` runs an argument array with the terminal attached and gives its
  status. There is no `time.sleep`; run the `sleep` command. `text.slice(s, start,
  length)` takes a length, not an end. `text.indexOf` gives null when absent.
  `try ... finally` works. A string literal cannot hold invalid UTF-8 (use
  `printf` in a command). Strings keep raw bytes and `text.isUtf8` sees them.
- A line may not start with `&&` or end with `+`; build long values in steps.
- Class fields can be assigned from outside the class (the lab tests set
  `b.probeDone = true`).

- Double-quoted literals interpolate `$(...)` and `${...}`. Anything from
  lesson text or learner input must stay in variables or files, never literals.
- `typeof` does not exist; the function is `type`.
- A failing command stops the script unless it is a condition, is followed by
  `||`, or is wrapped in `status()`, `capture()` or `try`.
- `$?` does not exist; use `status()`.

## For the DKSH scripting lessons (read from DKSH's own docs, then probed)

Sources read 2026-12-21: `docs/llm.md`, and in `language.md` the sections on
control flow, capturing output and status, try/catch, exit status, script
arguments and known limits; `advanced-scripting.md` ("Failure: what stops a
script", "Tests", "Debugging"); `shell.md` "Coming from bash"; `style.md`. The DKSH
documentation describes the DKSH repository, which is newer than the installed
0.16.0-alpha.5, so every lesson feature is probed on the installed version.

Probed on 0.16.0-alpha.5 (works): `exit(3)` (status 3); an uncaught failed command
ends the script with that command's status (7 stays 7); `error(CommandError("bad",
2))` ends it with status 2 and prints `error: bad`; `status(cmd)` gives the status
without raising; `cmd || print(...)` handles a failure; `cli.parse({}, {about})`
puts the arguments in `opts.args`; `dksh --test FILE` runs `test "name" { ... }`
blocks; `dksh -x` traces commands; `dksh -n` checks syntax; `input()`, `printErr()`.

Not on 0.16.0-alpha.5: `sys.requires` and `sys.version` (documented for a newer
build). Lessons must not use them until the minimum supported version is raised.

Facts to teach exactly as DKSH states them: a statement starting with a name that is
not a variable or function is a command; `status()` (expression) or bare `status`
(statement) replaces `$?`; `-e` is on by default in scripts and `set +e` turns it
off; a failure you look at (condition, `||`, `&&`, `!`, `status()`, `capture()`) does
not stop the script; `var` declares, `const` is read-only; `for (i in 0..n)` is
half-open; `list.push` appends; there is no `range()`, `eval`, here-document or
brace expansion.

The DKSH track as written: dksh-001 first script; dksh-002 arguments and `cli.parse`;
dksh-003 exit status (`status()`, `exit`); dksh-004 conditions; dksh-005 lists and
loops; dksh-006 functions; dksh-007 reading input and files; dksh-008
`try`/`catch`/`finally`; dksh-010 debugging with `-n`, `-x` and `printErr`; dksh-011 the
`ui` library. dksh-009 (tests with `dksh --test`) is not written; it needs a decision,
see docs/SCRIPT-VALIDATION-PROPOSAL.md.

Facts the lessons rely on, each probed on the installed dksh and again on 0.16.0-alpha.5
(the FenrirOS test machine); none needs alpha.6:

- `cli.parse` splits switches, options with values (`string`, `int`), `--name=value`,
  joined short switches (`-un 2`) and `--`; unknown options and a missing value end the
  script with status 2 and a message on standard error.
- Functions take the value first: `text.join(list, sep)`, `text.upper(s)`,
  `text.trim`, `text.split(s, sep)`, `text.startsWith(s, prefix)`; there are no methods
  on strings (`str.join`, `"x".join` are errors).
- `status(command)` returns a command's status and never stops the script;
  `if COMMAND { }` takes a command without parentheses (`if (command)` is an error);
  `if !COMMAND` is not valid, but `COMMAND || ...` is.
- `$var` in a command is always one argument; use `--` before it when it may start
  with a dash.
- `int("0x1f")` and `int("1_0")` work (31 and 10), so they are not errors; `int("abc")`
  and `int("1.5")` raise an `Error`.
- `/` on two integers truncates toward zero; `a..b` is half open and `a..n + 1` parses
  as `a..(n + 1)`.
- `input()` returns `null` at the end of input; `file.lines("-")` reads standard input;
  a last line without a line break is still returned.
- `dksh -x` traces commands only (with file and line), not `print` or arithmetic.
- `dksh -n` reports undefined variables (E0001) as well as syntax errors; its status is 2.
- `ui.menu`, `ui.confirm`, `ui.input` and `ui.view` have text-level fallbacks that read
  standard input, which is how dksh-011 is judged. The prompts they print
  (`Choose [1]: `, `Really quit? [y/N] `) are DKSH's own words, so the expected output
  in dksh-011 must be refreshed if a later dksh changes them.
- A variable named `file` or `path` hides a built-in group and gives a warning on standard
  error; the lessons avoid those names.

## Unverified and next probes

- `ui.menu` full-screen mode was driven once by hand through a pseudo-terminal
  (it entered and left the alternate screen, accepted arrow keys and Enter, and
  restored the cursor). Resize and an 80x24 layout check are still to do, and
  this check is not part of the automated suite.
- A crash in the middle of an atomic progress write (power cut) is untested; a
  killed process mid-write is covered only by the temp-file-then-rename design.
- Stale-lock detection when `/proc` is absent, and pid reuse.
- The pty group, `term.writeRaw` and `term.readBytes` on a released dksh; the
  scroll-region layout and escape-sequence filter on a real terminal.
- Behaviour on dksh versions other than 0.16.0-alpha.5.
