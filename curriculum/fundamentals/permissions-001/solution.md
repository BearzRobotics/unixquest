# Solution

In the disposable lab only:

```console
$ cp note.txt secret.txt
$ chmod 600 secret.txt
$ ls -l secret.txt | cut -c 1-10
-rw-------
$ cat secret.txt
Training data: fictional access note.
```

An equivalent permission command is `chmod u=rw,go= secret.txt`. `cp` preserves
the note's text; `chmod` adjusts the permission bits. The trainer checks the
resulting file, not the commands. Owner and group names, size and dates vary
between systems.
