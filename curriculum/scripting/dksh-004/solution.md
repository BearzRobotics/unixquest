# Solution

In the disposable lab only:

```text
$ cat > describe.dksh <<< 'if (len(args) != 1) {
  printErr("usage: describe PATH\n")
  exit(2)
}
var p = args[0]
var kind = path.type(p)
if (kind == null) {
  print("${p}: missing\n")
  exit(1)
}
if (kind == "dir") {
  var n = len(file.list(p))
  if (n == 0) {
    print("${p}: empty folder\n")
  } else {
    print("${p}: folder, ${n} items\n")
  }
} else {
  var size = path.stat(p).size
  var hidden = text.startsWith(path.base(p), ".")
  if (size == 0) {
    print("${p}: empty file\n")
  } else if (hidden) {
    print("${p}: hidden file, ${size} bytes\n")
  } else {
    print("${p}: file, ${size} bytes\n")
  }
}'
```

Try it (a one-line version of the same script, so that this block can be tested):

```console
$ echo 'if (len(args) != 1) { printErr("usage: describe PATH\n"); exit(2) }; var p = args[0]; var kind = path.type(p); if (kind == null) { print("${p}: missing\n"); exit(1) }; if (kind == "dir") { var n = len(file.list(p)); if (n == 0) { print("${p}: empty folder\n") } else { print("${p}: folder, ${n} items\n") } } else { var size = path.stat(p).size; var hidden = text.startsWith(path.base(p), "."); if (size == 0) { print("${p}: empty file\n") } else if (hidden) { print("${p}: hidden file, ${size} bytes\n") } else { print("${p}: file, ${size} bytes\n") } }' > describe.dksh
$ dksh describe.dksh notes.txt
notes.txt: file, 12 bytes
$ dksh describe.dksh docs
docs: folder, 2 items
$ dksh describe.dksh empty-dir
empty-dir: empty folder
$ dksh describe.dksh .secret
.secret: hidden file, 4 bytes
$ print("${status(dksh describe.dksh nothing)}\n")
nothing: missing
1
```

The trainer does not read your code; it runs the script with a list of paths and
compares the output and status. Other orders and forms that give the same lines pass.
