#!/bin/sh
# Run every DKSH probe in this directory (read-only host checks; temp files only).
cd "$(dirname "$0")" || exit 1
for f in argv bwrap fs import rawbytes tty; do
  printf '### %s\n' "$f"
  dksh "$f.dksh" </dev/null 2>&1
done
printf '### ptyjobs\n'
if dksh -c 'help pty' >/dev/null 2>&1; then
  dksh ptyjobs.dksh </dev/null 2>&1
else
  echo "skipped: this dksh has no pty group"
fi
printf '### bwrap-limits\n'
if command -v bwrap >/dev/null 2>&1; then
  sh ./bwrap-limits.sh </dev/null 2>&1
else
  echo "skipped: bwrap is not installed"
fi
