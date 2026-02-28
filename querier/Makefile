# Make file for querier		Charles Lowney	CS 50	lab 6 	2/26/26
CC = gcc
CFLAGS = -Wall -pedantic -std=c11 -ggdb -I../libcs50 -I../common
MAKE = make

PROG = querier
OBJS =  ../libcs50/hashtable.o ../libcs50/webpage.o ../libcs50/file.o ../libcs50/mem.o ../libcs50/hash.o ../libcs50/counters.o
COMMONLIB = ../common/common.a

all: $(PROG) 

querier: querier.o $(OBJS) $(COMMONLIB)
	$(CC) $(CFLAGS) querier.o $(OBJS) $(COMMONLIB) -o $(PROG)

querier.o: querier.c querier.h
	$(CC) $(CFLAGS) -c querier.c -o querier.o


$(COMMONLIB):
	$(MAKE) -C ../common

VALGRIND = valgrind --leak-check=full --show-leak-kinds=all

valgrind: $(PROG) 
	$(VALGRIND) ./querier ../data/letters ../data/letters/lettersIndex

test:
	bash -v testing.sh > testing.out 2>&1
clean:
	rm -f $(PROG) *.o *~ core
	rm -f *~ *.o
	rm -f ../common/*.o 
	rm -f ../libcs50/*.o 

test:
	bash -v testing.sh > testing.out 2>&1

.PHONY: all valgrind clean test