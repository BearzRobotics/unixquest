# Solution

In the disposable lab only:

```console
$ mv invoice-march.txt invoice-april.txt docs/
$ mv draft.txt final.txt
$ rm scratch.tmp
$ ls -1
docs
final.txt
photos.txt
$ ls -1 docs
invoice-april.txt
invoice-march.txt
```

Copying with `cp` and then deleting the original with `rm` ends in the same
place, so it is accepted. What the trainer checks is the end result: the files
are in the new places, the old places are empty, and `photos.txt` is untouched.
Doing nothing does not pass, because the new files must exist too.
