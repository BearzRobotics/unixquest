# Solution

In the disposable lab only. One line is enough:

```console
$ echo 'var name = "world"; if (len(args) > 0) { name = args[0] }; print("Hello, ${name}!\n")' > greet.dksh
$ dksh greet.dksh Ada
Hello, Ada!
$ dksh greet.dksh
Hello, world!
```

The same script written over several lines, for example in `nano greet.dksh`, is
easier to read and works the same way:

```text
var name = "world"
if (len(args) > 0) {
    name = args[0]
}
print("Hello, ${name}!\n")
```

Another correct way is to choose the name in one expression or to print in each
branch of the `if`. The trainer does not read your code. It runs the script three
times, with `Ada`, with `Grace Hopper` and with no name, and compares what it prints.
