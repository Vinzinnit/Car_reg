CC=gcc
CFLAGS=-Wall -g

all: main

main: main.o file.o
	$(CC) $(CFLAGS) -o main main.o file.o

main.o: main.c structs.h file.h
	$(CC) $(CFLAGS) -c main.c

file.o: file.c file.h structs.h
	$(CC) $(CFLAGS) -c file.c

clean:
	rm -f *.o main registry.dat