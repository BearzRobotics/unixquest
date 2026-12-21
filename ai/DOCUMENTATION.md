# Documentation requirements

Documentation is a feature, not a release afterthought.

- Write for a beginner without assuming Unix jargon. Define a term on first
  use; explain why a step matters. Supply concise copyable examples, expected
  output, common mistakes, how to recover, and limitations.
- Distinguish POSIX, Bash, DKSH, GNU, BusyBox, BSD and distro-specific commands.
  Verify examples with the exact stated shell and utility implementations.
- Show destructive commands only in explicitly identified disposable labs.
  Avoid examples that learners could accidentally execute against their host.
- Each topic includes purpose, prerequisites, concepts, syntax, walkthrough,
  hands-on task, validation, graduated hints, solution, further reference.
- Use progressive disclosure; do not show answers before the learner requests
  them. Use ASCII diagrams when they clarify flow (files, pipes, partitions,
  process trees) and ensure screen-reader-friendly text explanations.
- Keep all user-facing docs available offline. Links supplement rather than
  replace necessary instructional material. Attribute cited material and note
  version and source where relevant. Do not fabricate man pages or DKSH behavior.
- Each public command/subcommand gets a useful --help and a man page where
  appropriate. Explicitly document positional arguments, defaults, option
  interactions, exit statuses, examples, config/state files and diagnostics.
- -h and --help must agree, be accessible without a sandbox, never perform work,
  and fit narrow terminals via sensible wrapping. --version reports actual
  version. Errors state what failed and what the user can do next.
- Follow docs/manpages/template.md. Update README, changelog, tests, help and
  schema documentation together whenever behavior changes.
- Label proposed, experimental, implemented and deprecated features accurately.
  Documentation examples are tested; list unverified examples explicitly.
