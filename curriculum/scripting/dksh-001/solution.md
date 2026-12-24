# Solution

In the disposable lab only:

```text
cat > greet.dksh <<< 'var name = "world"
if (len(args) > 0) {
  name = args[0]
}
print("Hello, ${name}!\n")'
```

```console
$ dksh greet.dksh Ada
Hello, Ada!
$ dksh greet.dksh
Hello, world!
```

Another correct way is to choose the name in one expression or to print in each
branch of the `if`. The trainer does not read your code. It runs the script three
times, with `Ada`, with `Grace Hopper` and with no name, and compares what it prints.
