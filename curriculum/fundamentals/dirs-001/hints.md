# Hints

1. Run `ls -1` to see what is here, and `ls -ld shared old-reports` to see the
   folders themselves (`-d` means "the folder, not what is inside it").
2. `mkdir -p reports/2026` builds both levels. Without `-p`, `mkdir` stops
   because `reports` does not exist yet.
3. `rmdir old-reports` removes a folder, but only an empty one. Do not use it on
   `shared`, which has a file in it.
4. `mkdir -m 700 private` makes a folder with the mode in one step. Or make it
   with `mkdir private` and then `chmod 700 private`.
5. `chmod 750 shared` gives the owner everything, the group read and enter, and
   others nothing. Check with `ls -ld shared | cut -c 1-10`: you want
   `drwxr-x---`.
