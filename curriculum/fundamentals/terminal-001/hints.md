# Hints

1. Run `ls -1`. You should see `welcome.txt`.
2. Run `cat welcome.txt`. The secret word follows the label `Secret word:` on
   one line. Ignore the other lines.
3. `echo WORD > reply.txt` writes WORD into reply.txt. Replace WORD with the
   secret word, typed exactly as you see it.
4. Run `cat reply.txt`. It should show only the word. If it shows more, run your
   `echo` command again; `>` replaces the file.
