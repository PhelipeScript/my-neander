CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -I..

OBJS = main.o parser.o lexer.o

all: parser

parser: $(OBJS)
	$(CC) $(CFLAGS) -o parser $(OBJS)

main.o: main.c parser.h
	$(CC) $(CFLAGS) -c main.c

parser.o: parser.c parser.h
	$(CC) $(CFLAGS) -c parser.c

lexer.o: ../lexer/lexer.c ../lexer/lexer.h
	$(CC) $(CFLAGS) -c ../lexer/lexer.c -o lexer.o

clean:
	rm -f *.o parser
