# Hints

1. Start with `#!/bin/bash` and `set -eu`.
2. Check `"$#"` first; for a wrong count write to `>&2` and `exit 2`.
3. `rc=0` then `n=$(grep -c -F -- "$word" "$target" 2>/dev/null) || rc=$?` keeps the script alive when grep fails.
4. After it, `rc` is 0 or 1 when grep answered and 2 when it could not read the file. `[ "$rc" -gt 1 ]` tests for that.
5. Always quote `"$word"` and `"$target"`.
