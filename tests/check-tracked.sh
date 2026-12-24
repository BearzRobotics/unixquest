#!/bin/sh
# Everything under curriculum/ and tests/ must be in git, or a release archive
# lacks it while the working copy still passes. Skipped outside a git checkout.
cd "$(dirname "$0")/.." || exit 1
git rev-parse --git-dir > /dev/null 2>&1 || { echo "skipped: not a git checkout"; exit 0; }
missing=$(git ls-files --others -- curriculum tests)
if [ -n "$missing" ]; then
  echo "not in git (ignored or not added):"
  echo "$missing"
  exit 1
fi
echo "every lesson and test file is in git"
