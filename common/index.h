/*
*   index.h     Charles Lowney  2/18/26
*   Lab 5
*   This file is the header file for a module to create the index datastructure for use by TSE's indexer
*   
*  This is a module providing the data structure to represent the in-memory index, and functions to read and write index files
*
*   The key data structure is the index, mapping from word to (docID, #occurrences) pairs.
*   The index is a hashtable keyed by word and storing counters as items. The counters is keyed 
*   by docID and stores a count of the number of occurrences of that word in the document with that ID
*/




#ifndef INDEX__H
#define INDEX__H

#include "counters.h"
#include "hashtable.h"
#include <stdbool.h>
#include <stdio.h>

/*
Creates the index
User is responsible for calling index_deleteIndex() to free memory this method allocates.
*/
bool index_initializeIndex(int hashtableSize);

/*
Inserts a word into the hashtable
returns true on success, false on failure (or if index has not been initialized)
*/
bool index_insertItem(char *word, int docID);

/*
Inserts a initializes a word and counter pair to some value
If the word already has this docID associated with it, whatever the count was will be overwritten
returns true on success, false on failure (or if index has not been initialized)
*/
bool index_initializeItem(char *word, int docID, int count);

/*
given an open file (initialized for writing), this function writes the index to it 
This function will NOT close the file, user is responsible for that
*/
void index_writeIndex(FILE *indexFile);

/*
given an open file, this function will load the index stored within into the index datastructure
this function will NOT close the file, user is responsible for that
IF an index is already in existance, this function will delete it and override it with the loaded index
*/
bool index_loadIndex(FILE *indexFile);

/*returns a pointer to the index*/
hashtable_t* index_getIndex();

/*
*   returns a copy of the counters value for the inputted word
*   The USER is responsible for deleting/freeing the returned copy
*/
counters_t* index_getCountersCopy(const char* word);


/*
deletes the index datastructure, preforming all necessary frees etc. 
*/
void index_deleteIndex();

#endif