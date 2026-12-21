# Solution

In the disposable lab only:

```console
$ mkdir archive
$ mv inbox/report-draft.txt archive/report-final.txt
$ cp inbox/notes.txt archive/notes.txt
$ rm inbox/junk.tmp inbox/old.tmp
$ ls -1 inbox > inbox-list.txt
$ cat inbox-list.txt
notes.txt
$ ls -1 archive
notes.txt
report-final.txt
```

Another way to finish: copy the report with `cp` and then remove the draft with
`rm`. The result is the same, so it is accepted. What the trainer looks at is
the files that exist at the end, not the commands you typed.

Why the list is the proof: `inbox-list.txt` can only say `notes.txt` if the
report was moved out and both temporary files were removed.
