# Hints

1. A whole word is `\bcat\b`. Use `grep -P`.
2. `-o` prints only the match. Start at the beginning of the line, skip to the
   first quote, and drop that with `\K`: `^[^"]*"\K`. Then take as little as
   possible up to the next quote: `.*?(?=")`.
3. A number followed by ` USD` is `\d+(?= USD)`. Use `-o`.
4. A word is `(\w+)`. The same word again, after a space, is ` \1`.
5. Surround the doubled pair with `\b`: `\b(\w+) \1\b`.
