CC=gcc
CFLAGS=-Wall -pthread

all:
	$(CC) src/*.c -o server $(CFLAGS)

clean:
	rm -f server
