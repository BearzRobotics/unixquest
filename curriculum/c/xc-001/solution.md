# Solution

```text
$ clang --target=aarch64-linux-gnu -c -o arm.o t.c
$ clang --target=riscv64-unknown-elf -c -o rv.o t.c
$ readelf -h arm.o | awk '/Machine:/ { print $NF }' > arm.txt
$ readelf -h rv.o | awk '/Machine:/ { print $NF }' > rv.txt
$ clang --target=aarch64-linux-gnu -dM -E -x c /dev/null | awk '/__SIZEOF_POINTER__/ { print $3 }' > ptr64.txt
$ clang --target=armv7a-linux-gnueabihf -dM -E -x c /dev/null | awk '/__SIZEOF_POINTER__/ { print $3 }' > ptr32.txt
```
