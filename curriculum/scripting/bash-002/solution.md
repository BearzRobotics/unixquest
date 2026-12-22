# Solution

In the disposable lab only. Written over several lines in an editor, or with `cat`:

```text
$ cat > shout.sh <<'DONE'
#!/usr/bin/env bash
upper=0
prefix=""
usage() {
  echo "usage: shout [-u] [-p PREFIX] WORD..." >&2
  exit 2
}
while getopts ":up:" opt; do
  case "$opt" in
    u) upper=1 ;;
    p) prefix=$OPTARG ;;
    *) usage ;;
  esac
done
shift $((OPTIND - 1))
line="$*"
if [ "$upper" -eq 1 ]; then
  line=${line^^}
fi
printf '%s%s\n' "$prefix" "$line"
DONE
$ chmod +x shout.sh
```

A tested one-line form, and a few runs:

```console
$ printf '%s\n' '#!/usr/bin/env bash' 'upper=0; prefix=""' 'while getopts ":up:" opt; do case "$opt" in u) upper=1 ;; p) prefix=$OPTARG ;; *) echo "usage: shout [-u] [-p PREFIX] WORD..." >&2; exit 2 ;; esac; done' 'shift $((OPTIND - 1))' 'line="$*"' 'if [ "$upper" -eq 1 ]; then line=${line^^}; fi' 'printf "%s%s\n" "$prefix" "$line"' > shout.sh
$ bash shout.sh hello world
hello world
$ bash shout.sh -u hello world
HELLO WORLD
$ bash shout.sh -u -p 'Log: ' disk full
Log: DISK FULL
$ bash shout.sh -up note: a b
note:A B
```
