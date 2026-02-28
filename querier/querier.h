/*
*   querier.h    Charles Lowney      CS 50, Lab 5    2/26/26
*   
*   header file for the TSE querier, implemented by querier.c
*
*   Dataflow through modules:
*   1. main parses parameters and passes them to other functions.
*   2. index_load receives the index file and returns an index.
*   3. answer_query loops over queries from stdin.
*   4. match_query computes the matching docs for each query.
*   5. index (module) includes functions that implement the index data structure, notably, index_load to load the index from indexFile.
*/


#ifndef QUERIER__H
#define QUERIER__H

#include <stdio.h>
#include "counters.h"

/* 
1. read a line from stdin
2. parse the query into an array of words
3. print the query for user reference
4. validate the query syntax
5. if valid, call answer_query
*/
void query_loop(char *pageDirectory);

/*
1. calls match_query to find the set of matching documents and their scores
2. loops while there are documents in the set with score > 0
------the top-scoring document
------print that document
------set that document's score to 0
*/
void answer_query(char* pageDirectory, char *words[], int num_words);


/*
1. treats the query as an "or sequence" of "and sequences".
2. initializes the orSequence as empty.
3. steps throught the words of the query, constructing a set of documents (with scores) for a current andSequence, until it hits "or" or the end of the line;
4. then it merges the current andSequence into the ongoing orSequence result,
5. and resets the andSequence to begin anew.
6. at end of line, return the orSequence.
*/
counters_t* match_query(char *words[], int num_words);



#endif