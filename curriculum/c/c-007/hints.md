# Hints

1. In `swap`, work with `*a` and `*b` (the values), and use one `int tmp`.
2. In `sum`, start `int total = 0;`, loop `for (int i = 0; i < n; i++)` and add `items[i]`.
3. In `largest`, keep a pointer `best` that starts at `items`; when `items[i] > *best`, set `best = &items[i]`; return `best`.
4. Build with `clang -Wall -Wextra -o ptrs main.c ptrs.c` and run `./ptrs > result.txt`.
5. Expected: `x=2 y=1`, `sum=17`, `largest=9 at index 1`, `v[1]=18`, `size=16 count=4`.
