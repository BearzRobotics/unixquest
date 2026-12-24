# Hints

1. A whole word is `\bcat\b`.
2. Capture what is between the first two quotes, lazily: `"(.*?)"`, then print
   `$1`.
3. A number followed by ` USD` is `\d+(?= USD)`. Use `while` and `/g` to get
   every one.
4. A word is `(\w+)`. The same word again, after a space, is ` \1`.
5. Surround the doubled pair with `\b`: `/\b(\w+) \1\b/`.
