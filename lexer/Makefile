CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -I..

all: lexer.o lexer

lexer: main.o lexer.o
	$(CC) $(CFLAGS) -o lexer main.o lexer.o

main.o: main.c lexer.h
	$(CC) $(CFLAGS) -c main.c

lexer.o: lexer.c lexer.h
	$(CC) $(CFLAGS) -c lexer.c

clean:
	rm -f *.o lexer
