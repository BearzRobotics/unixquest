# Solution

In the disposable lab only:

```text
$ cat > countdown.sh <<'DONE'
#!/usr/bin/env bash
if [ "$#" -ne 1 ]; then
  echo "usage: countdown N" >&2
  exit 2
fi
n=$1
while [ "$n" -gt 0 ]; do
  echo "$n"
  n=$((n - 1))
done
echo "liftoff"
DONE
$ cat > sizes.sh <<'DONE'
#!/usr/bin/env bash
if [ "$#" -ne 1 ]; then
  echo "usage: sizes DIR" >&2
  exit 2
fi
dir=$1
if [ ! -d "$dir" ]; then
  echo "$dir: not a folder"
  exit 1
fi
total=0
count=0
shopt -s dotglob nullglob
for p in "$dir"/*; do
  [ -f "$p" ] || continue
  size=$(wc -c < "$p")
  echo "${p##*/}: $size"
  total=$((total + size))
  count=$((count + 1))
done
echo "total: $total bytes in $count files"
DONE
```

Compact forms, tested here:

```console
$ printf '%s\n' 'if [ "$#" -ne 1 ]; then echo "usage: countdown N" >&2; exit 2; fi' 'n=$1' 'while [ "$n" -gt 0 ]; do echo "$n"; n=$((n - 1)); done' 'echo liftoff' > countdown.sh
$ printf '%s\n' 'if [ "$#" -ne 1 ]; then echo "usage: sizes DIR" >&2; exit 2; fi' 'dir=$1' 'if [ ! -d "$dir" ]; then echo "$dir: not a folder"; exit 1; fi' 'total=0; count=0' 'shopt -s dotglob nullglob' 'for p in "$dir"/*; do' '  [ -f "$p" ] || continue' '  size=$(wc -c < "$p")' '  echo "${p##*/}: $size"' '  total=$((total + size)); count=$((count + 1))' 'done' 'echo "total: $total bytes in $count files"' > sizes.sh
$ bash countdown.sh 3
3
2
1
liftoff
$ bash sizes.sh data
.hidden: 7
a.txt: 5
b.log: 3
c.empty: 0
total: 15 bytes in 4 files
$ bash sizes.sh none
total: 0 bytes in 0 files
```

Other correct versions exist, for example a `for i in $(seq "$n" -1 1)` countdown. The trainer
only compares what each script prints and its status.
