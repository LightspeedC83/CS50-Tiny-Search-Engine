/*
*   indexer.c    Charles Lowney      CS 50, Lab 5
*   
*   The indexer goes through files in a crawler output directory and creates an index of word to docID to # of Occurances datastructure
*/

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "indexer.h"
#include "webpage.h"
#include "word.h"
#include "index.h"

//local function declarations
char* int_to_str(int x);

int main(int argc, char *argv[]){
    if (argc != 3){ // input count check for indexer command line arguments
        fprintf(stderr, "Input Error: Indexer takes 2 arguments-- pageDirectory indexFilename\n");
        exit(1);
    }

    //extracting arguments
    char *pageDirectory = argv[1]; // pageDirectory is the pathname of a directory produced by the Crawler, and
    char *indexFilename = argv[2]; // indexFilename is the pathname of a file into which the index should be written; the indexer creates the file (if needed) and overwrites the file (if it already exists).

    if (pageDirectory == NULL ||  indexFilename ==NULL ){
        fprintf(stderr, "Input Error: NULL argument\n");
        exit(1);
    }


    // validating that pageDirectory is a directory produced by the crawler (i.e. contains a file of name ".crawler")
    //constructing the filepath for pageDirectory/.crawler
    char *crawlerMarker = "/.crawler";
    char  crawlerFP[strlen(pageDirectory)+strlen(crawlerMarker)+1];
    int n = snprintf(crawlerFP, sizeof(crawlerFP), "%s%s", pageDirectory,crawlerMarker);
    if (n <0 || (size_t)n >= sizeof(crawlerFP)){
        fprintf(stderr, "Error: could not format the pageDirectory/.crawler string\n");
        exit(1);
    }
    
    // trying to open the .crawler file in the directory
    FILE *crawlerFile = fopen(crawlerFP, "r");
    if (crawlerFile != NULL){ //if the crawler marker file exists
        fclose(crawlerFile); 
    } else { //if it doesn't
        fprintf(stderr, "Input Error: PageDirectory '%s' not able to be verified as crawler-produced\n", crawlerFP);
        exit(1);
    }


    // Verifying indexFilename is the pathname of a file that can be written, if it doesn't exist it will create it. 
    FILE *indexFile = fopen(indexFilename, "w");
    if (indexFile == NULL){
        fprintf(stderr, "The indexFilename is not a valid filepath for a file that can be written to\n");
        exit(1);
    }


    
    index_initializeIndex(900); // creating index datastructure

    // Building the index
    indexBuild(pageDirectory);

    index_writeIndex(indexFile); //saving the index datastructure
    fclose(indexFile); // close the index file

    index_deleteIndex(); // deleting indexdatastructure
    
}


void indexBuild(char *pageDirectory){
    //getting the first file from the pageDirectory
    int docID = 0;

    while (true){
        docID++; //incrementing our index lookup number

        //converting the docID to a string
        char *docIDStr = int_to_str(docID);

        //constructing the path name
        char pageFP[strlen(pageDirectory)+strlen(docIDStr)+2];
        snprintf(pageFP, sizeof(pageFP), "%s/%s", pageDirectory,docIDStr);
        free(docIDStr); //we have to free the docIDStr !!
        
        // trying to open the pageFP file
        FILE *pageFile = fopen(pageFP, "r");
        if (pageFile == NULL){ //if the crawler marker file exists
            if (docID==1){ //if pageDirectory/1 doesn't exist
                fprintf(stderr, "Input Error: the pageDirectory does not have a pageDirectory/1 file; cannot index\n");
                exit(1);
            } else{
                break; //if docID isn't 1, then we're at the end of the numbering of the files that exist in the pageDirectory/%d structure, and break out of the loop
            }
        }

        //now we have pageFile, it exists and we can work with it
        // we get the website URL from the file
        int bufferSize = 1024;
        char buffer[bufferSize];
        fgets(buffer, bufferSize, pageFile);
        buffer[strcspn(buffer, "\n")] = '\0'; //replacing the newline at the end with string terminator

        char *url = malloc(strlen(buffer) + 1); // we have to allocate memory for the url becasue webpage_delete tries to free the url
        strcpy(url, buffer); //copying the url from the buffer into the allocated memory

        char tmp[1024];
        fgets(tmp, sizeof(tmp), pageFile);  // iterating past line 2 so next file operation starts on line 3 (html part)

        long start = ftell(pageFile); //finding the start of the html part of the file

        fseek(pageFile, 0, SEEK_END); //seeking to the end, getting size of bytes contained
        long end = ftell(pageFile);

        fseek(pageFile, start, SEEK_SET); //going back to the start

        size_t size_html_part = (size_t)(end - start); //getting the size of the html part of the file
        char *html = malloc(size_html_part + 1); //allocating memory
        fread(html, 1, size_html_part, pageFile); //reading from start to end into our allocated memory
        html[size_html_part] = '\0'; //ending with a null terminating character

        if (html==NULL){
            fprintf(stderr, "Error: unable to read html from file doc id %d", docID);
            exit(1);
        }

        webpage_t *page = webpage_new(url, 0, html);
        if (page==NULL){
            fprintf(stderr, "Error: unable to create webpage from file with doc id %d", docID);
            exit(1);
        }
        indexPage(page, docID);

        webpage_delete(page);

        fclose(pageFile);
        

    }
}


void indexPage(webpage_t *page, int docID){
    int pos = 0; 
    while (true){
        char* nextWord = webpage_getNextWord(page, &pos); // getting the next word
        if (nextWord == NULL){ break; } //if we're at the end of the page

        if (strlen(nextWord) >= 3){ // if word is nontrivial
            char *normalizedNextWord = normalizeWord(nextWord);
            index_insertItem(normalizedNextWord, docID); //inserting into index. 
            free(normalizedNextWord); //free word because hashtable copies it
        }

        // incremmenting posisiton, freeing the word, preparing to restart loop
        pos++;
        free(nextWord);
    }
}



/*
local function that converts an integer to a string

***** User is responsible for free()ing the returned string *****
*/
char* int_to_str(int x) {
    int n = snprintf(NULL, 0, "%d", x);   // the number of characters  needed to print the integer as text (not counting '\0')
    char *str = malloc(n + 1);
    if (str == NULL) { return NULL; } //if bad malloc
    snprintf(str, n + 1, "%d", x);
    return str;
}
