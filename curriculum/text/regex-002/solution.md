# Solution

In the disposable lab only:

```console
$ grep -E '^([0-9]{1,3}\.){3}[0-9]{1,3}$' addresses.txt > ips.txt
$ grep -E 'colou?r' paint.txt > spelled.txt
$ grep -E '^(WARN|ERROR)' events.log > alerts.txt
$ sed -E 's/^([A-Za-z]+), ([A-Za-z]+)$/\2 \1/' people.txt > names.txt
$ cat names.txt
Ada Lovelace
Grace Hopper
Dennis Ritchie
```

`colou?r` does not match `colouur`, because `?` allows one `u` at most.
