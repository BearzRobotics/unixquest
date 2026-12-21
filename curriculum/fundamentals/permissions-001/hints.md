# Hints

1. Run `ls -l` to see the current permissions, and `cat note.txt` to see the
   note.
2. `cp note.txt secret.txt` makes the copy and leaves the original unchanged.
3. Owner read (4) plus write (2) is 6. Group and others get 0, so the mode is
   600.
4. `chmod 600 secret.txt` applies it. Check with `ls -l secret.txt`: it should
   begin `-rw-------`.
