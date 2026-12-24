# Solution

In the disposable lab only:

```console
$ grep -P '\bcat\b' animals.txt > cats.txt
$ grep -oP '^[^"]*"\K.*?(?=")' users.txt > first.txt
$ grep -oP '\d+(?= USD)' prices.txt > usd.txt
$ grep -P '\b(\w+) \1\b' draft.txt > doubled.txt
$ cat usd.txt
3
25
4
```

`[^"]*(?=")` also works in place of `.*?(?=")`, and is the better habit when the
closing mark is a single character.
