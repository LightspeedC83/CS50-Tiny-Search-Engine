CC = gcc
CFLAGS = -Wall -pedantic -std=c11 -ggdb -I../libcs50 -I../common
MAKE = make

PROG = crawler
OBJS = crawler.o ../libcs50/bag.o ../libcs50/hashtable.o ../libcs50/webpage.o ../libcs50/file.o ../libcs50/mem.o ../libcs50/hash.o
COMMONLIB = ../common/common.a

all: $(PROG)

crawler: $(OBJS) $(COMMONLIB)
	$(CC) $(CFLAGS) $(OBJS) $(COMMONLIB) -o $(PROG)

crawler.o: crawler.c crawler.h
	$(CC) $(CFLAGS) -c crawler.c -o crawler.o

$(COMMONLIB):
	$(MAKE) -C ../common

VALGRIND = valgrind --leak-check=full --show-leak-kinds=all
ARGS ?= http://cs50tse.cs.dartmouth.edu/tse/letters ../data/letters 1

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