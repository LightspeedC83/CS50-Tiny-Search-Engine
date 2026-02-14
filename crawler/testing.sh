#!/bin/bash

# testing file for crawler
# letters at depths 0,10, toscrape at depths 0,1, wikipedia at depths 0,1

make crawler

# testing valgrind
# make valgrind

#testing that crawler rejects wrong number of inputs
./crawler one two three four

./crawler one two

#making sure that crawler rejects non internal urls
./crawler http://en.wikipedia.org/wiki/James_Cook ../data/letters 1

# crawler rejects depths over maxdepth
./crawler http://cs50tse.cs.dartmouth.edu/tse/letters ../data/letters 35

# crawler rejects negative depth
./crawler http://cs50tse.cs.dartmouth.edu/tse/letters ../data/letters -1

#crawler rejects non integer depth
./crawler http://cs50tse.cs.dartmouth.edu/tse/letters ../data/letters one

#crawler rejects bad file path
./crawler http://cs50tse.cs.dartmouth.edu/tse/letters ../this/directory/doesnot/exist 0



# testing crawler on the letters direcrotry of the site
valgrind --leak-check=full --show-leak-kinds=all ./crawler http://cs50tse.cs.dartmouth.edu/tse/letters ../data/letters 1

# ./crawler http://cs50tse.cs.dartmouth.edu/tse/letters ../data/letters 0

# ./crawler http://cs50tse.cs.dartmouth.edu/tse/letters ../data/letters 1

# ./crawler http://cs50tse.cs.dartmouth.edu/tse/letters ../data/letters 1

# # ./crawler http://cs50tse.cs.dartmouth.edu/tse/letters ../data/letters 10

# # testing crawler on the toscrape direcrotry of the site
# ./crawler http://cs50tse.cs.dartmouth.edu/tse/toscrape ../data/toscrape 0

# ./crawler http://cs50tse.cs.dartmouth.edu/tse/toscrape ../data/toscrape 1

# # testing the crawler on the wikipedia directory of the site
# ./crawler http://cs50tse.cs.dartmouth.edu/tse/wikipedia ../data/wikipedia 0

# ./crawler http://cs50tse.cs.dartmouth.edu/tse/wikipedia  ../data/wikipedia 1
