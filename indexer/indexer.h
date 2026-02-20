/*
*   header file for indexer program
*   LAB 5   Charles Lowney  2/18/26
*/


#ifndef INDEXER__H
#define INDEXER__H

#include "webpage.h"
/*
********* builds an in-memory index from webpage files it finds in the pageDirectory ******
*
* - creates a new 'index' object
* - loops over document ID numbers, counting from 1
* --- loads a webpage from the document file 'pageDirectory/id'
* --- if successful, 
* ----- passes the webpage and docID to indexPage
*/
void indexBuild(char* pageDirectory);


/*
*********** scans a webpage document to add its words to the index **********
*
* -steps through each word of the webpage,
* --- skips trivial words (less than length 3),
* --- normalizes the word (converts to lower case),
* --- looks up the word in the index,
* -----  adding the word to the index if needed
* --- increments the count of occurrences of this word in this docID
*/
void indexPage(webpage_t *page, int docID);

#endif