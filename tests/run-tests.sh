#!/bin/sh
# Run every automated check in this repository. Needs dksh and bubblewrap on the
# path. Exit status 0 only if everything passed. Sandboxed checks use throwaway
# workspaces; nothing touches your home directory or runs lesson content on the
# host. Usage: tests/run-tests.sh
cd "$(dirname "$0")/.." || exit 1
fail=0
run() {
  printf '== %s\n' "$*"
  if ! "$@" > /tmp/unixquest-test.$$ 2>&1; then
    cat /tmp/unixquest-test.$$
    fail=1
  else
    tail -n 1 /tmp/unixquest-test.$$
  fi
  rm -f /tmp/unixquest-test.$$
}
for t in content library progress achievements markdown highlight settings reference engine validator-v2 validator-v3 validator-v4 tui cli doctor bwrap bwrap-labs bwrap-inspect bwrap-engine bwrap-engine-v2 bwrap-judge bwrap-shell bwrap-shell-pty tui-pty; do
  run dksh --test "tests/$t.test.dksh"
done
run tests/check-tracked.sh
run dksh tests/verify-solutions.dksh
run dksh tests/verify-transcripts.dksh
run tests/probes/run-all.sh
if [ "$fail" -eq 0 ]; then echo "ALL PASSED"; else echo "SOME FAILED"; fi
exit "$fail"
