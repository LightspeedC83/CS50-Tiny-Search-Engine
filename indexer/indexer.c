
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "indexer.h"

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
    fprintf(crawlerFP, sizeof(crawlerFP), "%s%s", pageDirectory,crawlerMarker);
    // trying to open the .crawler file in the directory
    FILE *crawlerFile = fopen(crawlerFP, "r");
    if (crawlerFile != NULL){ //if the crawler marker file exists
        fclose(crawlerFile); 
    } else { //if it doesn't
        fprintf(stderr, "Input Error: PageDirectory not able to be verified as crawler-produced\n");
        exit(1);
    }


    // Verifying indexFilename is the pathname of a file that can be written, if it doesn't exist it will create it. 
    FILE *indexFile = fopen(indexFilename, "w");
    if (indexFile == NULL){
        fprintf(stderr, "The indexFilename is not a valid filepath for a file that can be written to\n");
        exit(1);
    }


    // Building the index
    indexBuild(pageDirectory, indexFilename);
    
}


void indexBuild(char *pageDirectory, char *indexFilename){
    //getting the first file from the pageDirectory
    int num = 0;

    while (true){
        num++; //incrementing our index lookup number

        //converting the num to a string
        char *numStr = int_to_str(num);

        //constructing the path name
        char pageFP[strlen(pageDirectory)+strlen(numStr)+2];
        fprintf(pageFP, sizeof(pageFP), "%s/%s", pageDirectory,numStr);
        free(numStr); //we have to free the numStr !!
        
        // trying to open the pageFP file
        FILE *pageFile = fopen(pageFP, "r");
        if (pageFile == NULL){ //if the crawler marker file exists
            if (num==1){ //if pageDirectory/1 doesn't exist
                fprintf(stderr, "Input Error: the pageDirectory does not have a pageDirectory/1 file; cannot index\n");
                exit(1);
            } else{
                break; //if num isn't 1, then we're at the end of the numbering of the files that exist in the pageDirectory/%d structure, and break out of the loop
            }
        }

        //now we have pageFile, it exists and we can work with it
        
        fclose(pageFile);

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
