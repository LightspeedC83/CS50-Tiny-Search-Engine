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


//local function declartation:
static void writeIndex_ht_helper(void *arg, const char* key, void *value);
static void writeIndex_ctrs_helper(void *arg, const int key, const int count);
static void counters_delete_wrapper(void *item);

//global variables
hashtable_t *index;

bool index_initializeIndex(int hashtableSize){
    index = hashtable_new(hashtableSize);
    return index != NULL;
}


bool index_insertItem(char *word, int docID){
    if (index==NULL){
        return false;
    }

    counters_t *ctrs = (counters_t*) hashtable_find(index, word);
    if (ctrs == NULL) { // if this word is not yet in the hashtable
        counters_t *newCtrs = counters_new(); //create new counters datastructure for it
        if (newCtrs==NULL){  // if coutners creation fails
            fprintf(stderr, "Error: failed to create a new counters datatstructure for %s", word);
            return false;
        }
        counters_add(newCtrs, docID); // increment the docID in the new counters datatstructure
        hashtable_insert(index, word, newCtrs); // insert new counters into our index under the word

    } else { // if the word already exists in the index
        counters_add(ctrs, docID);
    }

    return true;

}


bool index_initializeItem(char *word, int docID, int count){
    if (index==NULL){
        return false;
    }

    counters_t *ctrs = (counters_t*) hashtable_find(index, word);
    if (ctrs == NULL) { // if this word is not yet in the hashtable
        counters_t *newCtrs = counters_new(); //create new counters datastructure for it
        if (newCtrs==NULL){  // if coutners creation fails
            fprintf(stderr, "Error: failed to create a new counters datatstructure for %s", word);
            return false;
        }
        counters_set(newCtrs, docID, count); // set the docID and count pair for the word
        if (!hashtable_insert(index, word, newCtrs)){ return false; } // insert new counters into our index under the word


    } else { // if the word already exists in the index
        counters_set(ctrs, docID, count);
    }

    return true;
}


void index_writeIndex(FILE *indexFile){
    hashtable_iterate(index, indexFile, &writeIndex_ht_helper);
}

// helper function for write index
static void writeIndex_ht_helper(void *arg, const char* key, void *value){
    FILE *fp = (FILE *)arg; // have to typecast to FILE*
    fprintf(fp, "%s", key); // printing the word

    counters_t *ctrs = (counters_t*)value; //have to typecast to counters_t
    counters_iterate(ctrs, fp, &writeIndex_ctrs_helper);
    fprintf(fp, "\n");
}

//helper function for write index
static void writeIndex_ctrs_helper(void *arg, const int key, const int count){
    FILE *fp = (FILE *)arg; // have to typecast to FILE*
    fprintf(fp, " %d %d", key, count);
}

void index_deleteIndex(){
    hashtable_delete(index, counters_delete_wrapper);
}

static void counters_delete_wrapper(void *item){
    counters_t *ctrs = (counters_t*)item; 
    counters_delete(ctrs);
}