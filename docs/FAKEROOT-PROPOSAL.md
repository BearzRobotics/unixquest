# Fake root in the bubblewrap lab (proposal, not implemented)

Status: **proposed**. Nothing here is built. The probes below were run on
2026-12-22 with bubblewrap 0.11.1 on Ubuntu (kernel 7.0), as an ordinary user.

## What "fake root" means

The lab shell runs as user ID 0 inside its own user namespace (`bwrap --uid 0
--gid 0`). To the programs inside it is "root"; on the host it is still your
ordinary account with no extra rights. Root inside the lab is never host root
(docs/SANDBOX-SECURITY.md). Nesting stays blocked (`--disable-userns`).

## What the probes showed

| Try | Result |
| --- | --- |
| `id`, `whoami` (with a seeded `/etc/passwd`) | `uid=0`, `root`: works |
| `useradd -M alice`, `useradd -m bob`, `groupadd` into a seeded `/etc` | work; `/etc/passwd` gains the entries |
| `chown 1000 file` | **fails** (`Invalid argument`): only user 0 exists in the namespace, so no other owner can be named |
| root reading a mode-000 file | **fails** (`Permission denied`), even with `--cap-add CAP_DAC_OVERRIDE`; fake root is not all-powerful |
| `mount`, nested `unshare` | fail, as wanted |

So fake root can teach: what `id`/`whoami` print, the shape of `/etc/passwd` and
`/etc/group`, and creating and removing accounts and groups (`useradd`,
`usermod`, `groupadd`, `getent`). It cannot teach: ownership by another user,
`chown`, `su`, `sudo`, or "root ignores permissions". Those need a container or
VM backend.

## What it would need

1. A trusted profile name (`environment.profile = "fakeroot"`), resolved by the
   backend. The manifest's `environment.root` flag stays `false`: it means host
   root, which is never allowed.
2. A per-lab `etc/` folder on the host, seeded by the controller with a minimal
   `passwd`, `group` and `shadow`, bound read-write at `/etc` in the learner
   shell and read-only when the validator inspects. Without it, the accounts the
   learner made vanish when the shell ends and nothing can be checked.
3. A new check type (or `file_*` checks with a root choice) that reads `/etc`
   files of the lab, plus `docs/SANDBOX-SECURITY.md` and `docs/BACKEND-BWRAP.md`
   updates, and tests that the host files stay untouched.
4. Verification on a second machine: `useradd` comes from the `shadow` package,
   and FenrirOS may ship different tools.

## Decision needed

Build items 1 to 4, and then add a small "users and groups" lesson series? Or
leave users, ownership and `sudo` for the container and VM milestones?
