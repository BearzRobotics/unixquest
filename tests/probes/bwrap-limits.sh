#!/bin/sh
# Probe: resource limits and cleanup around a throwaway bubblewrap sandbox.
# Needs bwrap and a coreutils `timeout`. Uses only a temporary workspace.
# Prints one line per check: "ok ..." or "NOT-OK ...". Exit 1 if any NOT-OK.
W=$(mktemp -d) || exit 1
trap 'rm -r "$W"' EXIT
bw() { bwrap --unshare-all --die-with-parent --new-session --ro-bind /usr /usr \
  --symlink usr/bin /bin --symlink usr/lib /lib --symlink usr/lib64 /lib64 \
  --proc /proc --dev /dev --tmpfs /tmp --bind "$W" /work --chdir /work \
  --clearenv --setenv PATH /usr/bin:/bin -- "$@"; }
bad=0
chk() { if [ "$1" = yes ]; then echo "ok $2"; else echo "NOT-OK $2"; bad=1; fi; }

( ulimit -v 300000; bw bash -c 'x=$(head -c 400000000 /dev/zero | tr "\0" a); echo ${#x}' ) >/dev/null 2>&1
[ $? -ne 0 ] && r=yes || r=no; chk $r "address-space limit stops a 400 MB allocation"

( ulimit -f 1024; bw sh -c 'head -c 5000000 /dev/zero > big' ) >/dev/null 2>&1
s=$(wc -c < "$W/big"); [ "$s" -lt 1000000 ] && r=yes || r=no; chk $r "file-size limit stops a 5 MB write (got $s bytes)"

( ulimit -t 1; bw sh -c 'while :; do :; done' ) >/dev/null 2>&1
[ $? -ne 0 ] && r=yes || r=no; chk $r "CPU-time limit ends a busy loop"

timeout -s KILL 1 bwrap --unshare-all --die-with-parent --new-session --ro-bind /usr /usr \
  --symlink usr/bin /bin --symlink usr/lib /lib --symlink usr/lib64 /lib64 -- /usr/bin/sleep 7129 >/dev/null 2>&1
[ $? -eq 137 ] && r=yes || r=no; chk $r "wall-clock kill returns 137"
sleep 0.5; n=$(pgrep -f -x '/usr/bin/sleep 7129' | wc -l); [ "$n" -eq 0 ] && r=yes || r=no; chk $r "no sleep left after the kill"

timeout -s KILL 3 bwrap --unshare-all --die-with-parent --new-session --ro-bind /usr /usr \
  --symlink usr/bin /bin --symlink usr/lib /lib --symlink usr/lib64 /lib64 -- sh -c 'sleep 7128 & echo started' >/dev/null 2>&1
sleep 0.5; n=$(pgrep -f -x 'sleep 7128' | wc -l); [ "$n" -eq 0 ] && r=yes || r=no; chk $r "background child dies with the sandbox"

c=$(bw sh -c 'yes | head -c 3000000' 2>/dev/null | head -c 1000 | wc -c); [ "$c" -eq 1000 ] && r=yes || r=no; chk $r "host can bound what it reads from a flood"
exit $bad
