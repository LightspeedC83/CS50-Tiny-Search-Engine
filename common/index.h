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

#include "../libcs50/hashtable.h"
#include "counters.h"
#include <stdbool.h>

/*
Inserts a word into the hashtable
*/

bool index_insertItem(hashtable_t index, char *word, int docID);



#endif