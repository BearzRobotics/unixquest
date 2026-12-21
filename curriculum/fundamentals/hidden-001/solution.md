# Solution

In the disposable lab only:

```console
$ ls -a -1
.
..
.backup-note
readme.txt
$ cp .backup-note found.txt
$ cat found.txt
Code word: harbor
```

`ls -a` reveals `.backup-note`. `cp` copies it to `found.txt`. `cat
.backup-note > found.txt` is equally correct, because the trainer checks the
resulting file.

The order in which `ls -a` lists names can differ between systems; the lab
shown here sorts names in the plain "C" order.
