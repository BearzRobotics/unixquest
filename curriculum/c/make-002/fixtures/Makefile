CC = clang

calc: main.o calc.o
	$(CC) -o calc main.o calc.o

main.o: main.c calc.h
	$(CC) -c main.c

calc.o: calc.c calc.h
	$(CC) -c calc.c

run: calc
	./calc

clean:
	rm -f calc main.o calc.o

.PHONY: run clean
