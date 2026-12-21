# Engineering instructions

## Scope and workflow

- Implement unixquest, a DKSH-first Unix/Linux education application.
- Preserve GPL-2.0-only; do not import incompatible code, proprietary course
  content, or copyrighted exercises without a suitable license.
- Read SPECS.md, DOCUMENTATION.md and docs/ROADMAP.md before coding. Consult
  the relevant detailed specification when working on a subsystem.
- Keep source, documentation, sample content and tests synchronized.
- Start with the active milestone. Make small, testable changes; do not silently
  broaden scope or add dependencies. Record design decisions that change contracts.
- Respect existing user changes. Never claim an unimplemented feature works.
- No automatic system modifications, privileged setup or destructive commands
  against the development host. Ask before consequential changes outside the repo.

## DKSH-first rules

- Write application logic, TUI orchestration, content loading and progress
  management in DKSH. Bash is a taught shell, not the application language.
- Inspect the installed dksh version and upstream implementation before choosing
  APIs. Do not assume Bash syntax, POSIX compatibility, module import syntax,
  JSON/TOML APIs, PTY APIs, FFI or structured pipeline behavior.
- Verify questionable language constructs with small runnable probes. Record
  the minimum supported DKSH version and verified API assumptions.
- If a required capability is missing, isolate it behind an adapter and document
  the gap. Prefer improving DKSH upstream to duplicating large subsystems.
  A small native helper is permitted only with documented rationale and approval.
- Execute external programs with argument arrays or equivalent safe invocation;
  never concatenate untrusted lesson/student text into host shell commands.
- Avoid hidden dependencies on GNU-specific utilities, package managers,
  init systems or a particular distro. Document every required backend utility.

## Security and quality gates

- Enforce docs/SANDBOX-SECURITY.md. All practice command execution occurs inside
  a lab; never substitute host execution when an isolation backend fails.
- Treat third-party content, fixtures, filenames, terminal output and student
  commands as untrusted. Keep the controller and trusted validation policy outside
  learner-writable paths.
- Do not add executable third-party setup/validation hooks until their execution
  and trust model is approved and tested.
- Use deterministic setup/validation; handle reset, cancellation, cleanup,
  signals, terminal restoration and missing capabilities.
- Test successful and unsuccessful attempts, malformed input, weird path names,
  noninteractive terminals, small windows and missing dependencies.
- Security tests use disposable environments and harmless canaries.
- Report exact tests run, runtime versions, skipped tests, known limitations and
  any changed public behavior. Do not mark a milestone complete without evidence.
