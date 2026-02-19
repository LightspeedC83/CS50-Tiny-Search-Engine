/*
*   index.c     Charles Lowney  2/18/26
*   Lab 5
*   This file is a module to create the index datastructure for use by TSE's indexer
*   This is a module providing the data structure to represent the in-memory index, and functions to read and write index files
*
*   The key data structure is the index, mapping from word to (docID, #occurrences) pairs.
*   The index is a hashtable keyed by word and storing counters as items. The counters is keyed 
*   by docID and stores a count of the number of occurrences of that word in the document with that ID
*/


#include "hashtable.h"
#include "counters.h"
#include <stdbool.h>


hashtable_t *ht;