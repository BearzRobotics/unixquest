# Hints

1. `put_text`:
   ```c
   while (*s != '\0') {
     *uart = (unsigned char)*s;
     s++;
   }
   ```
2. In `_start` call `put_text("hello from bare metal\n");` before the endless loop.
3. In `link.ld` add `. = 0x80000000;` as the first line inside `SECTIONS { ... }`.
4. Build with the long command from Step 5, including `-mcmodel=medany`.
5. `readelf -h boot.elf | awk '/Entry point/ { print $NF }' > entry.txt`; for the machine use `/Machine:/`.
6. `grep -q 'hello from bare metal' boot.elf && echo yes > has-text.txt`.
