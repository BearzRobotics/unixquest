# Isolation and security specification

No execution backend ships in this template. Security is a requirement and
must be demonstrated, not inferred from using a container or namespace.

## Threat model

Learners may run arbitrary commands, make destructive mistakes, consume
resources and inspect their lab. Lesson packs can contain malicious metadata,
paths, content or fixtures. A learner may modify any learner-writable file.
Protect host files, credentials, devices, other labs, network, progress and
trusted validation configuration. Do not market this as a hardened hostile
multi-tenant service; kernel/hypervisor vulnerabilities remain a risk.

## Default-deny policy

- Refuse to run as host root. No sudo, setuid helpers chosen by content,
  privileged containers, host daemon sockets, host /home or host /dev mounts.
- Provide an isolated lab root, unprivileged identity, minimal /dev and safe
  /proc where needed. No inherited sensitive environment, tokens, SSH agent,
  host session sockets, arbitrary host bind mounts or writable host paths.
- Use explicit read-only runtime image mounts, per-lab writable storage and
  independent process/user/network isolation appropriate to backend.
- Disable external networking by default. Networking lessons use controlled
  private lab networks with no external route; never silently enable access.
- Apply enforceable limits for processes, memory, disk, CPU, runtime and
  output, with cleanup of subprocesses. If required controls cannot be
  established, deny launch. Document exactly which controls the backend offers.
- Sanitize noninteractive display of untrusted strings (control characters,
  escape sequences, hyperlinks). For interactive PTY rendering, filter or
  disable terminal features capable of affecting host state, such as clipboard
  and arbitrary queries; evaluate the terminal's behavior before release.
- All paths beneath pack/lab roots must be canonicalized and confinement must
  handle symlinks, races, traversal and archive extraction. Reject absolute
  paths, parent traversal, symlinks, hardlinks and special files in v1 packs.
- Never trust content-provided command strings, executable hooks or runtime
  images. Validate manifest schemas against an allowlist, then enforce policy
  in the controller independently. Do not run setup/validation code on host.

## Proposed backends

| Backend | Scope | Mandatory restrictions |
| --- | --- | --- |
| Bubblewrap | unprivileged filesystem labs | verified namespaces and mounts; minimal runtime; no external network; separate PID namespace; limits via verified mechanism |
| Rootless Podman | administration labs using compatible images | rootless user namespaces; drop unnecessary capabilities; no privileged mode or host mounts; verify service support per image |
| QEMU | boot, block devices, kernel, init, SELinux, full-system recovery | disposable qcow2 overlay; read-only verified base; no host disk/device pass-through; no shared directories; constrained guest networking; unprivileged QEMU |

A temporary directory, chroot alone, shell command filter or fake shell is
not sufficient isolation. Root inside a guest is never host root. Do not
assume container labs can reproduce full init or kernel behavior.

## Setup and validation

v1 supports declarative fixture creation and checks only. Copy fixtures using
trusted code with safe path handling and deterministic modes. Inspect inside
the sandbox using controller-chosen trusted validation logic. Validator policy
must not be writable by the learner; check regular file type without following
symlinks where appropriate. If an inspection cannot run safely, report an
infrastructure error, not a failed student answer.

Future executable extensions need explicit trust/import policy, review,
isolation, signatures or checksums as applicable, and a new schema version.
A checksum confirms integrity, not author trust.

## Lifecycle and tests

Track labs by opaque generated IDs, own only registered resources, clean on
reset/exit/error, and discover orphaned resources after interruption. Never
delete a path merely because content or state points to it. Preserve diagnostic
metadata safely. Provide clear capability errors.

Before enabling each backend, test using harmless external canary files,
environment scrubbing, attempted network access, process isolation,
symlink traversal, resource exhaustion under strict limits, interrupted setup,
crash recovery, terminal restoration and cleanup. Test both normal and
malicious packs. Do not run these tests against important host paths.
