
CC = gcc
CFLAGS = -Wall -pedantic -std=c11 -ggdb -I../libcs50 -I../common
MAKE = make

PROG = indexer
OBJS =  ../libcs50/hashtable.o ../libcs50/webpage.o ../libcs50/file.o ../libcs50/mem.o ../libcs50/hash.o ../libcs50/counters.o
COMMONLIB = ../common/common.a

all: $(PROG) indextest

indexer: indexer.o $(OBJS) $(COMMONLIB)
	$(CC) $(CFLAGS) indexer.o $(OBJS) $(COMMONLIB) -o $(PROG)

indexer.o: indexer.c indexer.h
	$(CC) $(CFLAGS) -c indexer.c -o indexer.o


indextest: indextest.o $(COMMONLIB)
	$(CC) $(CFLAGS) indextest.o $(COMMONLIB) $(OBJS) -o $@

indextest.o: indextest.c
	$(CC) $(CFLAGS) -c indextest.c -o $@

$(COMMONLIB):
	$(MAKE) -C ../common

VALGRIND = valgrind --leak-check=full --show-leak-kinds=all
ARGS ?= ../data/letters ../data/letters/lettersIndex
TESTARGS ?= ../data/letters/lettersIndex ../data/letters/newlettersIndex

valgrind: $(PROG) indextest
	$(VALGRIND) ./$(PROG) $(ARGS)
	$(VALGRIND) ./indextest $(TESTARGS)

clean:
	rm -f $(PROG) *.o *~ core
	rm -f *~ *.o
	rm -f ../common/*.o 
	rm -f ../libcs50/*.o 

test:
	bash -v testing.sh > testing.out 2>&1

.PHONY: all valgrind clean test