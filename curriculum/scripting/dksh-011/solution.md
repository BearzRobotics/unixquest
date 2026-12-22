# Solution

In the disposable lab only:

```text
$ cat > launcher.dksh <<< 'var items = ["Say hello", "Count to three", "Quit"]
while (true) {
  var choice = ui.menu(items, {title: "Main menu"})
  if (choice == null) { break }
  if (choice == 0) {
    print("Hello!\n")
  } else if (choice == 1) {
    for (i in 1..4) { print("${i}\n") }
  } else {
    if (ui.confirm("Really quit?")) { break }
  }
}
print("Goodbye\n")'
```

A one-line version, tested here, and a run with the answers `1`, `3` and `y`:

```console
$ echo 'var items = ["Say hello", "Count to three", "Quit"]; while (true) { var choice = ui.menu(items, {title: "Main menu"}); if (choice == null) { break }; if (choice == 0) { print("Hello!\n") } else if (choice == 1) { for (i in 1..4) { print("${i}\n") } } else { if (ui.confirm("Really quit?")) { break } } }; print("Goodbye\n")' > launcher.dksh
$ printf '1\n3\ny\n' | dksh launcher.dksh
Main menu
1) Say hello
2) Count to three
3) Quit
Choose [1]: Hello!
Main menu
1) Say hello
2) Count to three
3) Quit
Choose [1]: Really quit? [y/N] Goodbye
```

The trainer does not read your code. It runs the script with several prepared sets of
answers and compares what is printed.
