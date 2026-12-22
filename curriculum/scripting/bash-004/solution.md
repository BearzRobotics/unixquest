# Solution

In the disposable lab only:

```text
$ cat > describe.sh <<'DONE'
#!/usr/bin/env bash
if [ "$#" -ne 1 ]; then
  echo "usage: describe PATH" >&2
  exit 2
fi
p=$1
if [ ! -e "$p" ]; then
  echo "$p: missing"
  exit 1
fi
if [ -d "$p" ]; then
  n=$(ls -A -- "$p" | wc -l)
  if [ "$n" -eq 0 ]; then
    echo "$p: empty folder"
  else
    echo "$p: folder, $n items"
  fi
else
  size=$(wc -c < "$p")
  name=${p##*/}
  if [ "$size" -eq 0 ]; then
    echo "$p: empty file"
  elif [[ $name == .* ]]; then
    echo "$p: hidden file, $size bytes"
  else
    echo "$p: file, $size bytes"
  fi
fi
DONE
```

A tested compact form, and some runs:

```console
$ printf '%s\n' 'if [ "$#" -ne 1 ]; then echo "usage: describe PATH" >&2; exit 2; fi' 'p=$1' 'if [ ! -e "$p" ]; then echo "$p: missing"; exit 1; fi' 'if [ -d "$p" ]; then' '  n=$(ls -A -- "$p" | wc -l)' '  if [ "$n" -eq 0 ]; then echo "$p: empty folder"; else echo "$p: folder, $n items"; fi' 'else' '  size=$(wc -c < "$p"); name=${p##*/}' '  if [ "$size" -eq 0 ]; then echo "$p: empty file"; elif [[ $name == .* ]]; then echo "$p: hidden file, $size bytes"; else echo "$p: file, $size bytes"; fi' 'fi' > describe.sh
$ bash describe.sh notes.txt
notes.txt: file, 12 bytes
$ bash describe.sh docs
docs: folder, 2 items
$ bash describe.sh empty-dir
empty-dir: empty folder
$ bash describe.sh .secret
.secret: hidden file, 4 bytes
$ bash describe.sh nothing; echo $?
nothing: missing
1
```

The trainer does not read your code; it runs the script with a list of paths and
compares the output and status. Other orders and forms that give the same lines pass.
