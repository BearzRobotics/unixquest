# Solution

In the disposable lab only:

```console
$ find var -name incident.log
var/log/app/web/archive/2026/incident.log
$ cp var/log/app/web/archive/2026/incident.log found-incident.log
$ cat found-incident.log
Incident 4021: cache node restarted.
```

Without typing the path:

```console
$ cp "$(find var -name incident.log)" found-incident.log
```

Both work because the trainer checks the copy, not the commands.
