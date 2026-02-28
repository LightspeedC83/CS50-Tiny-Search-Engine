/*
*   index.c     Charles Lowney  2/18/26
*   Lab 5
*   This file is a module to create the index datastructure for use by TSE's indexer
*   This is a module providing the data structure to represent the in-memory index, and functions to read and write index files
*
*   The key data structure is the index, mapping from word to (docID, #occurrences) pairs.
*   The index is a hashtable keyed by word and storing counters as items. The counters is keyed 
*   by docID and stores a count of the number of occurrences of that word in the document with that ID
*   
*   Updated for lab 6 with index_loadIndex() 2/26/26 Charles Lowney 
*/


#include "hashtable.h"
#include "counters.h"
#include "index.h"
#include <stdbool.h>


//local function declartation:
static void writeIndex_ht_helper(void *arg, const char* key, void *value);
static void writeIndex_ctrs_helper(void *arg, const int key, const int count);
static void counters_delete_wrapper(void *item);
static void copy_item(void* arg, const int key, const int count);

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


bool index_loadIndex(FILE *indexFile){
    if(indexFile==NULL){return false;}
    if(index!=NULL){
        index_deleteIndex();
    }

    //getting the number of lines in the index file
    long num_lines = 0;
    int c;

    while ((c = fgetc(indexFile)) != EOF) {
        if (c == '\n') {
            num_lines++;
        }
    }
    rewind(indexFile); //resetting file to beginning
    
    //creating the index datastructure
    index_initializeIndex((int)num_lines);

    //reading the oldIndexFile
    char line[4096];
    char word[256];

    while (fgets(line, sizeof(line), indexFile) != NULL) { //condition of while loop reads in the word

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
    return true;
}


hashtable_t* index_getIndex(){
    return index;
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



///// counters copy /////
counters_t* index_getCountersCopy(const char* word){
    counters_t* copy = counters_new();
    counters_iterate(hashtable_find(index, word), copy, copy_item);
    return copy;
    
}

static void copy_item(void* arg, const int key, const int count){
  counters_t* copy = arg;
  counters_set(copy, key, count);
}

/// delete index ///

void index_deleteIndex(){
    hashtable_delete(index, counters_delete_wrapper);
    index = NULL;
}

static void counters_delete_wrapper(void *item){
    counters_t *ctrs = (counters_t*)item; 
    counters_delete(ctrs);
}