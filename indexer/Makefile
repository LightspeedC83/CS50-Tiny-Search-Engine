
CC = gcc
CFLAGS = -Wall -pedantic -std=c11 -ggdb -I../libcs50 -I../common
MAKE = make

PROG = indexer
OBJS = indexer.o ../libcs50/hashtable.o ../libcs50/webpage.o ../libcs50/file.o ../libcs50/mem.o ../libcs50/hash.o ../libcs50/counters.o
COMMONLIB = ../common/common.a

all: $(PROG)

indexer: $(OBJS) $(COMMONLIB)
	$(CC) $(CFLAGS) $(OBJS) $(COMMONLIB) -o $(PROG)

indexer.o: indexer.c indexer.h
	$(CC) $(CFLAGS) -c indexer.c -o indexer.o

$(COMMONLIB):
	$(MAKE) -C ../common

VALGRIND = valgrind --leak-check=full --show-leak-kinds=all
ARGS ?= ../data/letters ../data/letters/lettersIndex

valgrind: $(PROG)
	$(VALGRIND) ./$(PROG) $(ARGS)


clean:
	rm -f $(PROG) *.o *~ core
	rm -f *~ *.o
	rm -f ../common/*.o 
	rm -f ../libcs50/*.o 

test:
	bash -v testing.sh > testing.out 2>&1

.PHONY: all valgrind clean test