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
