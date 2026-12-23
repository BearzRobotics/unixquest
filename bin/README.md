# Launcher

`unixquest` is the command-line launcher, a small dksh script that calls
`src/cli.dksh`. Run it from a checkout with dksh 0.16.0-alpha.6 or newer on the path:

```sh
bin/unixquest                         # the menu
bin/unixquest list
bin/unixquest progress
bin/unixquest validate-content curriculum
bin/unixquest --help
```

Implemented: the menu, `list`, `progress`, `validate-content`, `--help` and
`--version`. `lesson` is not implemented and exits with status 3; `doctor` checks this computer.
The menu's practice lab needs Linux, bubblewrap 0.8.0 or newer, and the
programs listed in docs/BACKEND-BWRAP.md; if any is missing it says so and
starts nothing. There is no host-shell fallback and no installer. See
docs/manpages/unixquest.md.
