CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -I..

OBJS = main.o cpu.o memory_image.o loader.o ui.o

all: programa

programa: $(OBJS)
	$(CC) $(CFLAGS) -o programa $(OBJS)

main.o: main.c cpu.h loader.h memory_image.h ui.h
	$(CC) $(CFLAGS) -c main.c

cpu.o: cpu.c cpu.h memory_image.h
	$(CC) $(CFLAGS) -c cpu.c

memory_image.o: memory_image.c memory_image.h
	$(CC) $(CFLAGS) -c memory_image.c

loader.o: loader.c loader.h memory_image.h
	$(CC) $(CFLAGS) -c loader.c

ui.o: ui.c ui.h cpu.h memory_image.h
	$(CC) $(CFLAGS) -c ui.c

clean:
	rm -f *.o programa
