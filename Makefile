CC=gcc
CFLAGS=-Wall -g

all: p7

p7: p7.c
	$(CC) $(CFLAGS) -o p7 p7.c

clean:
	rm -f p7