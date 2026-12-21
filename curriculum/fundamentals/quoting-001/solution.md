# Solution

In the disposable lab only:

```console
$ cp "meeting notes.txt" "meeting notes backup.txt"
$ ls -1
meeting notes backup.txt
meeting notes.txt
$ cat "meeting notes backup.txt"
Agenda: review the plan.
```

Single quotes work the same way:
`cp 'meeting notes.txt' 'meeting notes backup.txt'`.
