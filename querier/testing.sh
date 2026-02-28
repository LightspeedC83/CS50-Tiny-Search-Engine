#!/bin/bash

# testing querier too few inputs
./querier ../data/letters 

# testing querier too many inputs
./querier one two three 

# testing querier if pageDirectory doesn't exist; good indexFile
./querier ../this/directory/does/not/exist ../data/letters/lettersIndex

# testing querier inputs with pageDirectory exists but not crawler produced; good indexFile
./querier ../common ../data/letters/lettersIndex

# testing querier inputs with pageDirectory exists, has .crawler, doesn't have pageDirectory/1 file; good indexFile
./querier ../data/z_tester ../data/letters/lettersIndex

# testing querier with good pageDirectory but indexFile doesn't exist
./querier ../data/letters ../data/letters/thisindexfilesurelydoesnotexist

# testing querier with a good pageDirectory but unreadable indexFile
cp ../data/letters/lettersIndex /tmp/unreadableIndex #stup
chmod 000 /tmp/unreadableIndex #setup

# should fail
./querier ../data/letters /tmp/unreadableIndex

chmod 644 /tmp/unreadableIndex # cleanup 
rm -f /tmp/unreadableIndex # cleanup 


# testing querier with good command line inputs and queries from test files
# all these queries are bad, and should be rejected by querier
./querier ../data/letters ../data/letters/lettersIndex < test_queries_bad.txt


# testing querier with good command line inputs and queries from test files
# all these queries are good, and should be searched (some are blanks and should be ignored)
./querier ../data/letters ../data/letters/lettersIndex < test_queries_good.txt


# testing with fuzzquery
./fuzzquery ../data/letters/lettersIndex 50 011235 > test_queries_fuzz.txt
./querier ../data/letters ../data/letters/lettersIndex < test_queries_fuzz.txt

# testing the querier with valgrind
valgrind --leak-check=full --show-leak-kinds=all ./querier ../data/letters ../data/letters/lettersIndex < test_queries_mixed.txt


