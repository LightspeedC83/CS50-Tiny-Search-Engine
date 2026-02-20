# Makefile for common directory
# Lab 4 CS 50 - Charles Lowney 2/12/26

CC = gcc
CFLAGS = -Wall -pedantic -std=c11 -ggdb -I../libcs50

LIB = common.a
OBJS = pagedir.o index.o word.o

all: $(LIB)

$(LIB): $(OBJS)
	ar rcs $(LIB) $(OBJS)

pagedir.o: pagedir.c pagedir.h
	$(CC) $(CFLAGS) -c pagedir.c -o pagedir.o

index.o: index.c index.h
	$(CC) $(CFLAGS) -c index.c -o index.o

word.o: word.c word.h
	$(CC) $(CFLAGS) -c word.c -o word.o

clean:
	rm -f *.o *.a *~ core

.PHONY: all clean