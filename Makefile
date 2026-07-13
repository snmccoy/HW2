CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11

search: main.o directory.o
	$(CC) $(CFLAGS) main.o directory.o -o search

main.o: main.c directory.h
	$(CC) $(CFLAGS) -c main.c

directory.o: directory.c directory.h
	$(CC) $(CFLAGS) -c directory.c

clean:
	rm -f search *.o
