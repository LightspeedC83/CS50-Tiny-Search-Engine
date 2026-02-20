## indexer.c

The indexer will do input and argument processing in the main() function
There will be the following functions implemented in the header file:
```c
void indexBuild(char* pageDirectory, char *indexFilename);
void indexPage(webpage_t *page, int docID);
```

## index.c (in common)
The index.c program has a global hashtable with counter keys that is the index. index.c implements methods that create the index hashtable, insert an item into the index, write the index to an open file, deleting the index. The user is responsible for deleting the index by calling the relevant function after they are done with it. 
```c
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
given an open file, this function writes the index to it 
This function will NOT close the file, user is responsible for that
*/
void index_writeIndex(FILE *indexFile);

/*
deletes the index datastructure, preforming all necessary frees etc. 
*/
void index_deleteIndex();
```

## word.c (in common)
takes in a char* string and returns an all lowercase version of it. The user is responsible for free()ing the returned string
```c
char * normalizeWord(char *word);
```

## implementation 
indexer uses the index.c module methods for creating and writing the index and uses word.c module for normalizing words. The index_initializeItem() function isn't used by the indexer but needs to be used by the indextest.c file to read created indexes
