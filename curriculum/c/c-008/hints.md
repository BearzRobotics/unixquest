# Hints

1. `str_length`: `int n = 0; while (s[n] != '\0') n++;` then return `n`.
2. `str_copy`: copy `src[i]` to `dst[i]` while `src[i]` is not `'\0'`, then store `'\0'` at `dst[i]`.
3. `str_reverse`: `i = 0`, `j = str_length(s) - 1`; while `i < j`, swap `s[i]` and `s[j]` and move both.
4. `str_upper`: if `s[i] >= 'a' && s[i] <= 'z'`, subtract `'a' - 'A'`.
5. Build `clang -Wall -Wextra -o mystr main.c mystr.c` and `./mystr > result.txt`.
