# Solution

In the disposable lab only:

```text
cat > greet.sh <<'DONE'
#!/usr/bin/env bash
echo "Hello, ${1:-world}!"
DONE
```

```console
$ chmod 755 greet.sh
$ ./greet.sh Ada
Hello, Ada!
$ ./greet.sh
Hello, world!
$ ./greet.sh 'Grace Hopper'
Hello, Grace Hopper!
$ ls -l greet.sh | cut -c1-10
-rwxr-xr-x
```

The same script written over several lines, for example in `nano greet.sh`, is easier to
read and works the same way:

```text
#!/usr/bin/env bash
name=${1:-world}
echo "Hello, $name!"
```

Other correct ways exist: an `if [ "$#" -gt 0 ]` test, or `printf` instead of `echo`.
The trainer does not read your code. It checks the permissions, then runs the script
with `Ada`, with `Grace Hopper` and with no name, and compares what it prints.
