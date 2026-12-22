# Curriculum plan

Every topic progresses through explanation, worked example, guided exercise,
independent task and optional challenge. Mastery is demonstrated by ability to
solve new problems, not by repeatedly running one command.

| Path | Concepts and practical outcomes |
| --- | --- |
| 01 Unix fundamentals | terminal, prompt, commands and arguments, paths, hierarchy, pwd/cd/ls, man/help, exit status |
| 02 Core utilities | file creation, copying, renaming, links, permissions, find, stat, archives and checksums; navigate and organize a workspace |
| 03 Shell fundamentals | quoting, globbing, redirections, pipelines, variables, environment, history, process exit codes; track distinctions between POSIX, Bash and DKSH |
| 04 Text processing | grep, sed, awk, sort, uniq, cut, tr, wc, regex, editors, text and JSON; extract useful information from logs |
| 05 Shell programming | shell-specific syntax, conditionals, loops, functions, script arguments, error handling, testing and debugging; automate backups and reports |
| 06 Administration | identities, groups, ownership, ACLs, processes, signals, packages, service management, logs; recover stopped services |
| 07 Networking | interfaces, addresses, subnets, routing, DNS, DHCP, ports, SSH and firewalls; diagnose broken connectivity inside a private lab |
| 08 Storage | block devices, filesystems, mount, fstab, partitions, LVM, Btrfs, backup and recovery; operate on disposable guest disks only |
| 09 Security | privilege, least privilege, authentication, SSH configuration, audit, file integrity, SELinux/AppArmor differences; correct policy/label faults in supported guests |
| 10 Advanced Unix | boot, init, namespaces, containers, kernel interfaces, debugging and rescue; recover a deliberately broken VM |
| 11 Developer tools | Git, compiler toolchains, make/build systems, GDB, strace, ELF and libraries; diagnose build/runtime failures |
| 12 Practical exams | multi-stage scenarios with explicit objectives and independent assessment; troubleshoot unfamiliar faults |

## Initial content backlog

| Sequence | Lesson idea | Validation idea |
| --- | --- | --- |
| 1 | Meet the terminal | locate a marker and produce a file |
| 2 | Where am I? | create a correct nested directory structure |
| 3 | Organize a messy workspace | file layout and contents |
| 4 | Protect the secret (included) | file exists, content preserved, permissions 0600 |
| 5 | Find the missing log | report contains matching entries |
| 6 | Pipes and redirection | report generated from input dataset |
| 7 | Archive a project | archive contains expected files |
| 8 | Read a manual | solve a task using self-selected documented options |

The sample is standalone for engine development; connect prerequisites once
preceding lessons are authored. Do not claim courses exist until authored/tested.

## Shell tracks

Share portable concepts and examples where verified. Keep distinct explanations,
syntax, solutions and assessments where Bash and DKSH differ. DKSH structured
pipelines are elective advanced content; teach text pipelines first. Verify
language syntax against actual versions. Do not make knowledge of DKSH a
prerequisite for Bash learners or vice versa.

## Profiles

- generic-posix: portable shell/utility subset (only after a POSIX shell is
  supported; do not label DKSH POSIX-compliant without evidence).
- generic-linux: baseline Linux environment, common utilities, Bash/DKSH.
- fenriros: APK, Dinit, DKSH, DKBuild, util-core/util-unix, and recovery.
- debian-ubuntu: APT, systemd.
- fedora: DNF, systemd, SELinux.
- alpine: APK, OpenRC, BusyBox.
- arch: Pacman, systemd.
- freebsd: pkg, rc, BSD utilities; guest or supported host in later release.

Profiles pin image and utility versions, specify actual feature availability,
and declare which lessons apply. A profile is not proof of support: only tested
profile/backend combinations are published as supported.

## Campaign and mastery

Fictional junior operator advances through Apprentice, Operator, Technician,
Administrator, Systems Engineer and Unix Master. Use practical milestones,
not XP alone, to unlock advanced exams. Award XP once per lesson ID; repeat
practice is always allowed. Hints do not punish learners; track independently
demonstrated mastery separately from completion. No required timed tasks.

Ranks and achievements (implemented 2026-12-21): ranks follow total XP (Apprentice 0, Operator 400, Technician 1000, Administrator 2000, Systems Engineer 3500, Unix Master 5500; provisional) and achievements are earned from completed lessons. Both are worked out from progress each time they are shown, give no XP and store nothing.

Missions (the first three exist: misplaced log, wrong permissions, tidy downloads; the rest are planned): misplaced log, wrong permissions, full guest disk, bad DNS,
service bound to wrong address, missing shared library, SELinux label issue,
failed build and broken boot. Provide realistic symptoms, discoverable evidence,
multiple legitimate fixes, reset and instructor explanation. Never require
weakening a host security policy.

## Accessibility

Use short explanations, optional expanded reference, predictable keyboard
controls, readable labels, line-oriented output, no color-only feedback,
and no mandatory animations or timers. Offer a way to export plain text for
screen readers and offline review. Future audio may be optional; core lessons
must work without audio or internet.

## Notes for the Bash scripting track (written: bash-001 to bash-009)

Error handling must teach Bash's strictness options, because Bash keeps going after
a failing command by default while DKSH stops. Verified with Bash on this machine:

- `set -e` stops the script at the first failing command. It does not fire for a
  command guarded by `||`, `&&` or `if`.
- `set -u` makes an unset variable an error.
- `set -o pipefail` makes a pipeline fail if any step fails, not only the last.
- Teach the exit status with `$?`; DKSH has no `$?` and uses `status()` in an
  expression, so the two lessons must not borrow each other's wording.
- DKSH's own page for people coming from Bash is `help bash` in dksh
  (docs/shell.md, "Coming from bash", in the DKSH repository). It lists `set -e`,
  `set +e`, `set -x` and `set -h` as the same in DKSH, with `-e` on by default for
  scripts. Point learners at it instead of duplicating it, and keep the Bash track's
  wording consistent with it.
