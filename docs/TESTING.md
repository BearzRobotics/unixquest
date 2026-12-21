# Testing plan

Tests are required before a feature is considered implemented. No runtime tests
have run in this template. Use the actual supported DKSH interpreter, not Bash
as a substitute for the application.

- Unit: schema validation; duplicate IDs; unknown fields; invalid UTF-8,
  traversal, invalid octal modes; missing/cyclic prerequisites; progress
  migrations; XP idempotency; fake backend error paths.
- Integration: launch on each supported backend/profile, validate incorrect
  and correct states, reset/reopen, interrupt and clean up, persist progress.
- PTY/TUI: keyboard-only traversal, resize, narrow terminal, no color, EOF,
  interrupt, restore original terminal settings; full-screen alternatives.
- Security: backend canaries and policy tests from SANDBOX-SECURITY.md.
- Content: run every example using the specified shell/profile; verify
  expected output and alternative correct solutions. Include negative fixtures.
- Offline: use a prepared environment without internet; no implicit downloads.

Record interpreter version, backend/image digest, operating system, test
command, expected/actual outcome, skips and limitations. Add a repository
test runner once DKSH syntax and dependency strategy are established.
