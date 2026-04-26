CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -I..

all: assembler

assembler: main.o assembler.o
	$(CC) $(CFLAGS) -o assembler main.o assembler.o

main.o: main.c assembler.h
	$(CC) $(CFLAGS) -c main.c

assembler.o: assembler.c assembler.h
	$(CC) $(CFLAGS) -c assembler.c

clean:
	rm -f *.o assembler
