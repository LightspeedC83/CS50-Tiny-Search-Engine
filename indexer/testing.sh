#!/bin/bash

#testing file for the indexer

## testing with invalid arguments

#testing with no arguments
./indexer 

# testing with too many arguments
./indexer one two three

#testign with too few arguments
./indexer one

#testing with too many (valid) arguments
./indexer ../data/letters ../data/letters/lettersIndex ../data/toscrape

# testing with valid directories but improper formatting
./indexer ../data/letters/ ../data/letters/lettersIndex/

# #alternate valid directory bad formatting testing
# ./indexer ../data/letters ../data/letters/lettersIndex/

#alternate valid directory bad formatting testing
./indexer ../data/letters/ ../data/letters/lettersIndex 

# testing with a non crawler produced directory
./indexer ../common ../data/letters/lettersIndex 

#testing with a valid pageDirectory nonexistent output path
./indexer ../data/letters ../data/letters/this/directory/does/not/exist/outputfilename

#testing invalid indexFile (read-only directory) 
mkdir -p /tmp/readonlydir #creating a temporary readonly directory
chmod a-w /tmp/readonlydir

./indexer ../data/letters /tmp/rodir/index.out

chmod u+w /tmp/rodir #getting rid of the temporary directory
rmdir /tmp/rodir

#testing invalid indexFile (existing, read-only file)
echo "hello" > /tmp/readonlyfile #creating a temporary readonlyfile
chmod a-w /tmp/readonlyfile

./indexer ../data/letters /tmp/readonlyfile

chmod u+w /tmp/readonlyfile #removing our temporary file
rm /tmp/readonlyfile

#testing with data/letters
./indexer ../data/letters ../data/letters/lettersIndex

cat ../data/letters/lettersIndex 



# running indexer valgrind to make sure there are no leaks
valgrind --leak-check=full --show-leak-kinds=all ./indexer ../data/letters ../data/letters/lettersIndex

#runnign indextest in valgrind
valgrind --leak-check=full --show-leak-kinds=all ./indextest ../data/letters/lettersIndex ../data/letters/newlettersIndex

#indextest testing
./indextest ../data/letters/lettersIndex ../data/letters/newlettersIndex 
cat ../data/letters/newlettersIndex 


# testing with data/toscrape
./indexer ../data/toscrape ../data/toscrape/toscrapeIndex

cat ../data/toscrape/toscrapeIndex

# testing with data/wikipedia
./indexer ../data/wikipedia ../data/wikipedia/wikipediaIndex

cat ../data/wikipedia/wikipediaIndex