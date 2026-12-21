# Hints

1. Run `ls -1 inbox` to see what is in the inbox. `ls -1` prints one name per
   line.
2. `mkdir archive` makes the new folder. `mv OLD NEW` moves a file, and the new
   name can include a different file name: `mv inbox/report-draft.txt
   archive/report-final.txt` moves and renames in one step.
3. `cp OLD NEW` copies and leaves the original in place. Copy
   `inbox/notes.txt` to `archive/notes.txt`.
4. `rm inbox/junk.tmp inbox/old.tmp` removes both temporary files. There is no
   undo: check the names first.
5. When the inbox holds only `notes.txt`, save the list with
   `ls -1 inbox > inbox-list.txt`. If the list is wrong, fix the inbox and run
   that command again; it replaces the old list.
