# Solution

`Makefile` (recipe lines start with a tab):

```text
CC = clang
CFLAGS = -Wall -Wextra
OBJS = main.o calc.o

calc: $(OBJS)
	$(CC) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(OBJS): calc.h

run: calc
	./calc

clean:
	rm -f calc $(OBJS)

.PHONY: run clean
```

```text
$ make
$ touch calc.c
$ make -n > plan-c.txt
$ make
$ touch calc.h
$ make -n > plan-h.txt
$ make -s run > result.txt
```
