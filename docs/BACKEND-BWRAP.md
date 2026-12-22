# Bubblewrap backend design

Status: **every operation is implemented (src/bwrap.dksh, src/inspector.dksh;
tests bwrap, bwrap-labs, bwrap-inspect, bwrap-engine, bwrap-shell,
bwrap-shell-pty) and the menu uses it. The interactive shell is a first
version with known limits (see "Interactive shell").** This page records what
was measured on the development machine and the design that follows from it. Nothing here is
a security claim until the backend exists and passes the tests in
docs/SANDBOX-SECURITY.md. Contract: docs/BACKEND-CONTRACT.md.

Measured on: Linux 7.0.0-48-generic, bubblewrap 0.11.1, dksh 0.16.0-alpha.5
(installed), unprivileged user namespaces allowed, `legacy_tiocsti` = 0.
Other kernels, distros and AppArmor/SELinux settings are **not tested**.
`probe` must check these at run time and answer `unavailable` when a check
fails; it must never run the lesson on the host instead.

## What was measured

| Question | Result | Where |
| --- | --- | --- |
| Memory limit via `ulimit -v` set before bwrap starts | a 400 MB allocation fails, 100 MB without the limit works | tests/probes/bwrap-limits.sh |
| File-size limit via `ulimit -f` | a 5 MB write stops at 512 KiB | same |
| CPU limit via `ulimit -t` | a busy loop is killed | same |
| Wall-clock limit via `timeout -s KILL` | status 137, no process left | same |
| Background child after the shell exits | dies with the sandbox (pid namespace) | same |
| Output flood | the host bounds what it reads | same |
| Inspect without trusting the workspace: run `dksh` inside a bwrap that binds the workspace read-only | a symlink to `/etc` gives "no such file"; a link that stays inside the workspace resolves | manual run, not yet a test |
| Interactive bash under `--new-session` with no pty from the host (hand-off) | **no job control** ("cannot set terminal process group"; flags `hiBHs`, no `m`) | manual run |
| Same shell on a dksh pty with `controlling: false` and `setsid -c` | job control works, Ctrl-C gives 130 | tests/probes/ptyjobs.dksh, needs a dksh with `pty` |

Fork bomb: `RLIMIT_NPROC` counts **tasks (threads) per user across the whole
host**, so a fixed number is useless (a limit below the user's current task count
stops bubblewrap itself). The wrapper therefore sets the limit to the user's
current task count plus 512 (`LIMIT_TASK_HEADROOM`). Measured with headroom 60:
60 sleepers alive, host processes could still fork, nothing left after the kill.

Not measured: disk-full on the workspace, memory use of `tmpfs`, and anything on
a non-Linux host.

## Decisions

- **No sudo, ever.** The backend refuses to run as root and needs only
  unprivileged user namespaces. Limits therefore use `ulimit` and `timeout`
  (user decision, 2026-12-21: asking learners for sudo would put people off).
  The cost: there is no per-sandbox process limit, only a per-user one. The
  backend counts the user's tasks from `/proc` and sets `ulimit -u` to that count
  plus 512. Caveats: the headroom is shared with anything else the user starts
  while the lab runs (a very busy account can starve the lab, or the lab can make
  the user's other programs fail to fork until it ends); threads count; `/proc`
  is Linux only. If the count cannot be read the lab is refused.
- **`--disable-userns` is mandatory.** Measured: with `--unshare-user
  --disable-userns`, `unshare -U` inside the lab fails ("No space left on
  device") while the shell still works; without it `unshare -U` succeeds.
  `--assert-userns-disabled` makes bwrap refuse to start if the protection is
  missing. bwrap 0.8.0 is the minimum version (the flag needs `--unshare-user`
  spelled out; `--unshare-all` alone is not enough).

## What `probe` checks (implemented)

`probe` answers `unavailable`, with a sentence saying what to do, unless all of
these hold; it runs no lesson content:

1. Linux, and not running as root.
2. `bwrap` found, version 0.8.0 or newer; `timeout` found.
3. A self-test inside the real sandbox flags: a host canary file is invisible,
   the environment holds only `PATH`, `HOME`, `TERM` (and `PWD`, which bwrap
   adds), `/proc/net/dev` shows no interface other than `lo`, and a nested
   `unshare -U` fails.

Tested with a fake host for each refusal (every check was removed in turn and
the tests failed) and once against this machine's real bwrap. Not tested: other
kernels, AppArmor or SELinux policies that block user namespaces (the
self-test would report them as "could not start"), distros without `/usr/bin`
merged layout, and a bwrap that lies about its version.

## Lab folders (implemented)

```text
STATE_HOME/unixquest/labs/        mode 0700, never a symbolic link
    1a2b3c4d5e6f7a8b/             mode 0700; the lab id is 16 random hex digits
        owner.json                {schema, id, pid, start, created}; never inside the sandbox
        work/                     the only folder a sandbox may bind
```

- `STATE_HOME` is `XDG_STATE_HOME` if absolute, else `~/.local/state`.
- `create` needs `probe` to pass first (remembered per backend object), refuses
  `network` or `root` requests, and refuses a labs folder that is a symlink.
- `setup` validates every fixture first (safe relative path, three octal digits
  and no setuid, setgid or sticky bit, text up to 64 KiB, at most 256 files,
  no duplicates, no path that is both a file and a folder) and writes only into
  an empty, freshly made `work/`. If writing fails half way it deletes
  `work/` and recreates it empty. It runs once per lab.
- `close` touches only labs this object created. Any other id, including one
  that looks valid and exists on disk, is "not closed" and changes nothing.
- Removal repeats its checks every time: valid id, a real folder (not a link)
  directly under the labs folder, and a marker naming that id. It first runs
  `chmod -R u+rwX` so a learner's `chmod 000` cannot block deletion; `chmod -R`
  and `rm -rf` do not follow symbolic links.
- `recover_orphans` removes a lab only if its owner is gone: the marker's pid
  has no process, **or** has a process with a different start time (pid reuse).
  It leaves alone, and reports as skipped: labs of a live owner, labs where
  `/proc` cannot answer, links, plain files, non-lab names, folders whose marker
  is missing or wrong. An empty skeleton without a marker is removed with `rmdir`
  (which cannot delete data); a skeleton with data is kept.

Host programs this needs, besides `bwrap`: `chmod`, `mkdir`, `rm`, `rmdir`,
`timeout` (checked by `probe`), and `od`, `head`, `tr` and `/dev/urandom` for
lab ids. No GNU-only options are used: `mkdir -m`, `chmod -R u+rwX`, `rm -rf --`.
Not verified on BSD or macOS.

Known limits: the pid/start-time check needs `/proc` (Linux); without it
nothing is recovered. A crash between making the folder and writing the marker
leaves an empty skeleton that the next recovery removes. Two controllers
sharing one labs folder are not coordinated beyond that ownership test.
Disk-full during setup is untested.

## Inspection and reset (implemented)

`inspect` never opens a learner-controlled path on the host. It runs the trusted
`src/inspector.dksh` with the running `dksh` inside a second sandbox (same
protections as a lab, plus a 10 second `timeout -s KILL`) in which:

- the workspace is bound **read-only** at `/work`;
- the inspector is bound read-only at `/inspect.dksh` and the running dksh at
  `/dksh`, outside anything the learner can write, so a planted `dksh` or
  `inspect.dksh` in the workspace changes nothing;
- the inspector checks the path again, uses `path.stat` without following the
  final link, reads only regular files of at most 64 KiB that are valid UTF-8,
  and prints one JSON line.

The host treats that line as untrusted: wrong shape, bad kind, bad mode, a
non-zero exit, a kill, or more than 200000 bytes of output is `error`. A link
is reported as a link, a FIFO or device as `other` and is never opened. A path
that goes through a link pointing at a host file reaches nothing: the host
path does not exist inside the sandbox.

`reset` deletes the whole workspace (after `chmod -R u+rwX` so unreadable
folders cannot block it) and rewrites the stored fixtures. A failure leaves an
empty workspace and a lab that counts as not set up.

Tested, with real bubblewrap, canaries outside the labs root, and a deliberate
break of each guard: links, FIFOs, huge, binary and unreadable files, fixture
impersonation, forged requests, injected failures and lies, and the real engine
and validator on lesson permissions-001 with a learner script run in a real
sandbox. **Not tested:** a truly hung inspector (the `timeout` is checked only
by its presence in the command, not by waiting for it), a workspace on a
different filesystem, and non-Linux hosts.

## Interactive shell (implemented, first version)

`interactive(lab, shell)` starts `bash --norc --noprofile -i` or `dksh -i` in the
lab sandbox and gives it the terminal dksh already has (no pty of our own).

**Measured on this machine** (pseudo-terminal from `script`, dksh 0.16.0-alpha.5):

| Observation | Consequence |
| --- | --- |
| Under `--new-session` the shell has no controlling terminal: "cannot set terminal process group", flags `hiBHs` (no `m`) | **No job control**: `fg`, `bg`, Ctrl-Z do not work |
| Ctrl-C goes to the host's foreground process group, not to the lab shell: bubblewrap dies, `--die-with-parent` takes the shell with it, and an untrapped dksh dies too | **Ctrl-C leaves the lab shell.** The controller traps SIGINT only while the shell runs, so it survives, reports "interrupted" and the lab (with its files) is kept |
| A killed or interrupted shell can leave the terminal in raw mode, with bracketed paste on | The controller saves `stty -g` first and on **every** path (exit, Ctrl-C, kill, an exception) restores it, then switches off bracketed paste, application cursor keys, mouse reporting and attributes, and shows the cursor |
| `bwrap --json-status-fd` writes `{"exit-code": N}` only if the sandboxed command ran and ended; a bubblewrap that is killed by Ctrl-C writes none | A missing code with no interrupt seen is an **error** ("the sandbox did not start the shell"); with an interrupt seen it is "interrupted". The file is untrusted text: size-capped, UTF-8, and a code of one to three digits |
| The status file descriptor is not inherited by the sandboxed shell | A learner cannot forge the outcome |
| bash writes `.bash_history`, dksh writes `.local/state/...` into `$HOME` | `HOME` is the workspace, so history and XDG state point into the sandbox's private `/tmp` (`HISTFILE=/dev/null`); the workspace holds only lesson files and the learner's own |

**Limits** (fail closed): a fixed `sh -c` wrapper applies `ulimit` for address
space (2 GiB), file size (64 MiB), CPU time (1 hour) and core files (0), and fixes the umask at 022 so new files get the modes the lessons show whatever the user's own umask is (found on FenrirOS, where it is 002), then
`exec`s `timeout --foreground -s KILL 14400` (4 hours) and bubblewrap. Every
value is an argument, never part of the script text. If a limit cannot be
applied the wrapper exits 97 and **no shell starts** (tested by lowering each
hard limit). `ulimit -c 0` cannot be provoked to fail. The process limit
(`ulimit -u`, user's task count + 512) is clamped to the user's hard limit when
that is lower, and the wrapper runs under bash because dash has no `ulimit -u`.

**Refuses** (status `unavailable`, nothing started) unless: the sandbox probe
passed, standard input and output are a terminal, and `stty -g` could be read so
the terminal can be restored. `TERM` is passed only if it is a plain name
(letters, digits, `. _ + -`, at most 40), otherwise `dumb`; nothing else from
the host environment reaches the lab.

**Known gaps, for the user to decide on:**

- **Output is not filtered.** The shell writes straight to your terminal, so a
  lesson file holding terminal control codes (title, clipboard, query
  sequences) could affect it when the learner prints it. docs/SANDBOX-SECURITY.md
  asks for filtering of interactive output; that is the embedded-terminal design
  (scroll region plus filter, decided 2026-12-20). Until then only trusted
  content should be practised, and `--content DIR` can point at untrusted content
  with no warning. A warning or confirmation for non-built-in content is not
  built.
- **TIOCSTI.** The test attempts keystroke injection from the lab and it fails,
  but this kernel has `dev.tty.legacy_tiocsti=0`, so that proves nothing about
  `--new-session` itself. The protection on older kernels is believed to be that
  the lab has no controlling terminal; this was **not verified**.
- **Terminal escapes after a kill.** A program that left the alternate screen
  on is not reset (switching it off blindly can move the cursor).
- **Ctrl-C and job control** need our own pty; the dksh development build has one
  (tests/probes/ptyjobs.dksh shows it works with `controlling: false`), but the
  installed dksh does not.

Host programs needed besides `bwrap`: `sh`, `stty`, `timeout` (GNU coreutils:
`--foreground`), `chmod`, `mkdir`, `rm`, `rmdir`, `od`, `head`, `tr`. The tests
that drive a real terminal also need `script` (util-linux) and `pgrep`.

## Design

**Workspace.** (Implemented as described above.) One private directory per lab, created with `mkdir` mode 0700
under `XDG_STATE_HOME/unixquest/labs/`, named by a random id. The lab id given
to callers is opaque and is not the path. A marker file with the owner pid and
start time lets `recover_orphans` find labs whose owner is gone. Cleanup removes
only directories that carry the marker and sit directly under that folder.

**Sandbox flags for the learner's shell** (verified individually above):
`--unshare-all` (no network), `--die-with-parent`, `--new-session`, read-only
`/usr` with `/bin`, `/lib`, `/lib64` links, `--proc /proc`, `--dev /dev`,
`--tmpfs /tmp`, only the lab workspace bound read-write at `/work`,
`--clearenv` then an explicit small environment (`PATH`, `HOME=/work`, `TERM`).
Nothing from the host home directory, no `/etc` beyond what the shell needs, no
sockets. `--cap-drop` is irrelevant for an unprivileged user and is not used.
`--unshare-user --disable-userns --assert-userns-disabled` are all required.

**Limits** are applied by a small wrapper started before bwrap: `ulimit` for
address space, file size, core files (0) and CPU, and `timeout -s KILL` for wall
clock on non-interactive steps. Interactive sessions get a long idle bound, not
a short one. The limits are defaults and need tuning with real lessons.
The process limit is the user's task count plus 512; see "Decisions".

**Inspection (validation).** The host must not read the learner's tree
directly: a learner can plant symlinks, FIFOs and huge files. Instead the
backend runs a trusted `dksh` script in a second, read-only sandbox that binds
the workspace read-only and prints one JSON line. That script uses
`path.stat` (which does not follow links) and reads regular files only, bounded
to 64 KiB. The script lives outside learner-writable paths. The backend parses
the JSON as untrusted data, checks its shape and size, and gives the engine only
the contract's `stat`/`read` results. Any failure is `error`, never a pass.

**Fixtures** are written by the backend from the engine's `{path, mode,
content}` entries after the path rules in src/content.dksh are applied again.
Fixture files are created by the host *before* the sandbox starts and are never
read back from the learner's tree.

**Reset** deletes the workspace contents by removing the lab directory and
recreating it, then runs `setup` again. It never touches saved progress.

**Hand-off first.** Implemented; see "Interactive shell" below.

**Embedded terminal later:** the same command through `pty.spawn(...,
{controlling: false})` with `setsid -c` inside, as measured. It needs a released
dksh with the `pty` group.

## Status of the release checklist

Done and tested (see the test list in tests/README.md): probe refusals (no
bubblewrap, old bubblewrap, root, non-Linux, missing timeout, each failed
self-test check); host files, environment and network invisible in the lab;
fixture and path attacks; link, FIFO and oversized-file handling in inspection;
resource limits applied and failing closed; orphan recovery after a crashed
controller; terminal restoration after exit, Ctrl-C and a killed shell; the first
lesson end to end through the menu.

Decisions made: no sudo; process limit = user's tasks + 512;
`--disable-userns` mandatory. The user approved this design on 2026-12-21.

Still open, and to be decided before this is offered beyond the bundled
lessons: filtering of the lab shell's output (a warning and confirmation now
appear for content that is not the built-in curriculum); proving the `--new-session` protection on a kernel where TIOCSTI
is enabled; a true per-sandbox process limit; other kernels, distributions,
AppArmor/SELinux policies, and non-Linux hosts.

Fixture folders: explicit `[[directories]]` get their mode last, deepest first;
folders that only exist because a fixture file is inside them are set to 0755, so
`ls -ld` does not depend on the user's umask (a second place where FenrirOS's
umask 002 showed up).

## The judge sandbox (schema 3)

`judge` runs a learner's script for a script check. It is a fresh bubblewrap
sandbox with the same protections as a lab, plus: the lab workspace bound
read-only at `/orig` and copied inside the sandbox into a 16 MiB tmpfs at `/work`
(so every call starts clean and nothing is written back), memory 512 MiB, files
1 MiB, CPU 30 s, the lab's process limit, and a wall-clock limit set by the case
(1 to 30 s). Standard input, output and error are files on the host that only the
wrapper opens; output over 64 KiB is flagged and discarded. Needs bubblewrap with
`--size` (0.11.1 here and 0.13.1 on FenrirOS were tested; 0.8.0 is the general
minimum and was not tested with the judge). Tests: tests/bwrap-judge.test.dksh.

## Tested on other systems

| System | Result |
| --- | --- |
| Ubuntu, Linux 7.0, AppArmor (unprivileged userns unrestricted), glibc, bwrap 0.11.1 | all suites pass |
| FenrirOS, Linux 7.3.8, SELinux enforcing/targeted, musl, bwrap 0.13.1, dksh 0.16.0-alpha.5 (2026-12-21) | all suites pass, including bwrap-shell-pty 9 of 9 |

Findings on FenrirOS:

1. The kernel's unconfigured `sit0` tunnel device is visible in a new network
   namespace. The probe now allows only such devices and also requires that the
   sandbox has no network route; the pty test counts only real interfaces.
2. Ctrl-C tests failed at first. **Cause: the test helper, not unixquest and not
   dksh.** `script -c CMD` starts CMD through `$SHELL -c`; on FenrirOS that is
   dksh, and `dksh -c` (like dash's `sh -c`, unlike bash's) stays as a parent in
   the same process group as the command, so the test's Ctrl-C killed it and
   `script` closed the terminal. With a bash controller the results were the same
   (0 of 10 survived under `SHELL=dksh`, 10 of 10 under `SHELL=/bin/bash`).
   `tests/pty-drive.sh` now pins a shell that runs the command directly. This
   affects only the tests; running `unixquest` from your own shell is unaffected.
   A dksh dev build (alpha.6) was not needed for the fix.
3. SELinux did not block the sandbox.

## The awk link (2026-12-21)

On some distros `/usr/bin/awk` is a link to `/etc/alternatives/awk`, and the lab has no `/etc`,
so `awk` was "not found" in the lab. `bwrap.toolLinkArgs()` checks the host: when the link leaves
`/usr` but resolves to a file inside `/usr`, the sandbox gets a read-only link at the same
place (`--symlink /usr/bin/gawk /etc/alternatives/awk`). The only visible effect is a folder
`/etc` holding just `alternatives/awk`. Nothing from the host `/etc` is exposed. Where
`awk` is a plain link inside `/usr`, no link is added and `/etc` does not exist.
