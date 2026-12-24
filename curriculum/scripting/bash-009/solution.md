# Solution

In the disposable lab only. The three fixes are the missing `; done` on the first loop,
`totl` that should be `total`, and the two conditions `i < n` that need `i <= n`. One way
to make them with `sed`:

```console
$ sed -i 's/total + i))$/total + i)); done/; s/\$totl/$total/; s/i < n/i <= n/g' report.sh
$ bash -n report.sh
$ bash -u report.sh 3
sum: 6
squares: 1 4 9
$ bash report.sh 10
sum: 55
squares: 1 4 9 16 25 36 49 64 81 100
```

Or open `nano report.sh`; the file should end up like this (the comment lines at the top
do not matter):

```text
#!/usr/bin/env bash
n=$1
total=0
for (( i = 1; i <= n; i++ )); do
  total=$((total + i))
done
squares=""
for (( i = 1; i <= n; i++ )); do
  squares="$squares $((i * i))"
done
echo "sum: $total"
echo "squares:$squares"
```

The trainer checks the syntax and runs the script with four values of N. It does not care
how you made the changes.
