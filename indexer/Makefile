



clean:
	rm -f $(PROG) *.o *~ core
	rm -f *~ *.o
	rm -f ../common/*.o 
	rm -f ../libcs50/*.o 

test:
	bash -v testing.sh > testing.out 2>&1

.PHONY: all valgrind clean test