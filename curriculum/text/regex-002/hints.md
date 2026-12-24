# Hints

1. Use `grep -E` or `sed -E`.
2. "One to three digits" is `[0-9]{1,3}`. Put that and `\.` in a group and
   repeat the group three times, then add the last number.
3. `u?` means the `u` may be there or not.
4. Group the two words: `^(WARN|ERROR)`.
5. Capture the last name and the first name, then write them as `\2 \1`:
   `sed -E 's/^([A-Za-z]+), ([A-Za-z]+)$/\2 \1/'`.
