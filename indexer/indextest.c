/*
The index tester shall:

1. execute from a command line with usage syntax
    a) ./indextest oldIndexFilename newIndexFilename
    b) where oldIndexFilename is the name of a file produced by the indexer, and
    c) where newIndexFilename is the name of a file into which the index should be written.
2. load the index from the oldIndexFilename into an inverted-index data structure.
3. create a file newIndexFilename and write the index to that file, in the format described below.

It need not validate its command-line arguments other than to ensure that it receives 
precisely two arguments; it may simply try to open the oldIndexFilename for reading and, later, 
try to open the newIndexFilename for writing. You may want to run this program as part of testing 
script that verifies that the output is identical to (or equivalent to) the input.

The index tester may assume that

The content of the index file follows the format specified below; thus your code 
(to recreate an index structure by reading a file) need not have extensive error checking.
*/

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "index.h"



int main(int argc, char* argv[]){
    if (argc != 3){ // input count check for indexer command line arguments
        fprintf(stderr, "Input Error: Indextester arguments-- oldIndexFilename newIndexFilenamen");
        exit(1);
    }

    //extracting arguments
    char *oldIndexFilename = argv[1]; 
    char *newIndexFilename = argv[2]; 

    if (oldIndexFilename == NULL || newIndexFilename ==NULL ){
        fprintf(stderr, "Input Error: NULL argument\n");
        exit(1);
    }

    //opening the oldIndexFilename file
    FILE *oldIndexFile = fopen(oldIndexFilename, "r");
    if (oldIndexFile==NULL){
        fprintf(stderr, "Error: oldIndexFilename could not be read\n");
        exit(1);
    }
    
    //getting the number of lines in the index file
    long num_lines = 0;
    int c;

    while ((c = fgetc(oldIndexFile)) != EOF) {
        if (c == '\n') {
            num_lines++;
        }
    }
    rewind(oldIndexFile); //resetting file to beginning
    
    //creating the index datastructure
    index_initializeIndex((int)num_lines);

    //reading the oldIndexFile
    char line[4096];
    char word[256];

    while (fgets(line, sizeof(line), oldIndexFile) != NULL) { //condition of while loop reads in the word

        int nconsumed = 0;

        // read the word, and record how many characters we consumed
        if (sscanf(line, " %255s %n", word, &nconsumed) < 1) {
            continue; // blank line
        }

        // now parse pairs from the remainder of THIS LINE only
        int docID, count;
        char *p = line + nconsumed;

        while (sscanf(p, " %d %d %n", &docID, &count, &nconsumed) == 2) {
            index_initializeItem(word, docID, count);
            p += nconsumed;
        }
    }


    //now we are going to write the index datastructure that we just read into the newIndexFile
    
    //opening the newIndexFilename file
    FILE *newIndexFile = fopen(newIndexFilename, "w");
    if (newIndexFile==NULL){
        fprintf(stderr, "Error: newIndexFilename could not be read\n");
        exit(1);
    }

    index_writeIndex(newIndexFile);

    //we delete the index datastructure to not leak memory!
    index_deleteIndex();
    fclose(oldIndexFile);
    fclose(newIndexFile);

    return 0;
}





