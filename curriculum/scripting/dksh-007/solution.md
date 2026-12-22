# Solution

In the disposable lab only:

```text
$ cat > scores.dksh <<< 'if (len(args) > 1) {
  printErr("usage: scores [FILE]\n")
  exit(2)
}
var source = "-"
if (len(args) == 1) {
  source = args[0]
  if (!isFile(source)) {
    print("${source}: not a file\n")
    exit(1)
  }
}
var count = 0
var total = 0
var bestName = ""
var bestScore = 0
for (line in file.lines(source)) {
  var row = text.trim(line)
  if (row == "" || text.startsWith(row, "#")) { continue }
  var parts = text.split(row, ",")
  var name = text.trim(parts[0])
  var score = int(text.trim(parts[1]))
  print("${name}: ${score}\n")
  count += 1
  total += score
  if (count == 1 || score > bestScore) {
    bestName = name
    bestScore = score
  }
}
if (count == 0) {
  print("no scores\n")
  exit(1)
}
print("count: ${count}\n")
print("average: ${total / count}\n")
print("best: ${bestName} (${bestScore})\n")'
```

A one-line version, tested here:

```console
$ echo 'if (len(args) > 1) { printErr("usage: scores [FILE]\n"); exit(2) }; var source = "-"; if (len(args) == 1) { source = args[0]; if (!isFile(source)) { print("${source}: not a file\n"); exit(1) } }; var count = 0; var total = 0; var bestName = ""; var bestScore = 0; for (line in file.lines(source)) { var row = text.trim(line); if (row == "" || text.startsWith(row, "#")) { continue }; var parts = text.split(row, ","); var name = text.trim(parts[0]); var score = int(text.trim(parts[1])); print("${name}: ${score}\n"); count += 1; total += score; if (count == 1 || score > bestScore) { bestName = name; bestScore = score } }; if (count == 0) { print("no scores\n"); exit(1) }; print("count: ${count}\n"); print("average: ${total / count}\n"); print("best: ${bestName} (${bestScore})\n")' > scores.dksh
$ printf 'ada,90\nbob,72\ncy,85\n' | dksh scores.dksh
ada: 90
bob: 72
cy: 85
count: 3
average: 82
best: ada (90)
$ dksh scores.dksh scores.csv
mia: 88
noah: 92
zoe: 92
count: 3
average: 90
best: noah (92)
```
