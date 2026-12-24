# Hints

1. `^` means the start of a line and `$` means the end.
2. For the errors: `grep '^ERROR' server.log > errors.txt`.
3. A real dot is `\.`, so the end of a config name is `\.conf$`.
4. One capital letter is `[A-Z]` and one digit is `[0-9]`. Write one class for
   each character, between `^` and `$`.
5. "One or more spaces" is two spaces followed by `*`, inside
   `sed 's/PATTERN/ /g'`.
