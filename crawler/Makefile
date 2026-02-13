# Makefile for crawler
# Lab 4 CS 50 - Charles Lowney 2/12/26

OBJS = ../common/pagedir.o bag.o hashtable.o hash.o mem.o webpage.o

# Uncomment the below file in order to turn on testing mode
# TESTING=-DMEMTEST

CFLAGS = -Wall -pedantic -std=c11 -ggdb $(TESTING) -I../lib
CC = gcc
MAKE = make

# for memory-leak tests
VALGRIND = valgrind --leak-check=full --show-leak-kinds=all

crawlertest: $(OBJS)
	$(CC) $(CFLAGS) $^ $(LIBS) -o $@

crawler.o: crawler.h 

.PHONY: test valgrind clean