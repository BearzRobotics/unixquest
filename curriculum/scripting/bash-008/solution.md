# Solution

In the disposable lab only:

```text
$ cat > sumfile.sh <<'DONE'
#!/usr/bin/env bash
set -u
if [ "$#" -ne 1 ]; then
  echo "usage: sumfile FILE" >&2
  exit 2
fi
target=$1
trap 'echo "end of report"' EXIT
if [ ! -f "$target" ] || [ ! -r "$target" ]; then
  echo "$target: cannot read"
  exit 1
fi
sum=0
skipped=0
n=0
while IFS= read -r line || [ -n "$line" ]; do
  n=$((n + 1))
  read -r row <<< "$line"
  [ -z "$row" ] && continue
  if [[ $row =~ ^-?[0-9]+$ ]]; then
    sum=$((sum + row))
  else
    echo "line $n: not a number"
    skipped=$((skipped + 1))
  fi
done < "$target"
echo "sum: $sum"
echo "skipped: $skipped"
DONE
```

A tested compact form:

```console
$ printf '%s\n' 'set -u' 'if [ "$#" -ne 1 ]; then echo "usage: sumfile FILE" >&2; exit 2; fi' 'target=$1' 'trap '"'"'echo "end of report"'"'"' EXIT' 'if [ ! -f "$target" ] || [ ! -r "$target" ]; then echo "$target: cannot read"; exit 1; fi' 'sum=0; skipped=0; n=0' 'while IFS= read -r line || [ -n "$line" ]; do' '  n=$((n + 1)); read -r row <<< "$line"' '  [ -z "$row" ] && continue' '  if [[ $row =~ ^-?[0-9]+$ ]]; then sum=$((sum + row)); else echo "line $n: not a number"; skipped=$((skipped + 1)); fi' 'done < "$target"' 'echo "sum: $sum"; echo "skipped: $skipped"' > sumfile.sh
$ bash sumfile.sh numbers.txt
line 3: not a number
line 6: not a number
line 8: not a number
sum: 29
skipped: 3
end of report
$ bash sumfile.sh nope.txt; echo $?
nope.txt: cannot read
end of report
1
```
