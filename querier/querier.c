
#include <stdio.h>
#include "index.h"

int main(int argc, char *argv[]){
    if (argc != 3){ // input count check for querier command line arguments
        fprintf(stderr, "Input Error: Querier takes 2 arguments-- pageDirectory indexFilename\n");
        exit(1);
    }

    //extracting arguments
    char *pageDirectory = argv[1]; // pageDirectory is the pathname of a directory produced by the Crawler, and
    char *indexFilename = argv[2]; // indexFilename is the pathname of a the indexer if it exists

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

    //verifying that pageDirectory/1 exists
    // formatting the string for pageDirectory/1
    char *docIDMarker = "/1";
    char  docIDFP[strlen(pageDirectory)+strlen(docIDMarker)+1];
    int n = snprintf(docIDFP, sizeof(docIDFP), "%s%s", pageDirectory,docIDMarker);
    if (n <0 || (size_t)n >= sizeof(docIDFP)){
        fprintf(stderr, "Error: could not format the pageDirectory/1 string\n");
        exit(1);
    }
    
    // trying to open the pageDirectory/1 file 
    FILE *docID1File = fopen(docIDFP, "r");
    if (docID1File != NULL){ //if the crawler marker file exists
        fclose(docID1File); 
    } else { //if it doesn't
        fprintf(stderr, "Input Error: PageDirectory/1 could not be read\n");
        exit(1);
    }


    // Verifying indexFilename is valid
    FILE *indexFile = fopen(indexFilename, "r");
    if (indexFile == NULL){
        fprintf(stderr, "The indexFilename cannot be read\n");
        exit(1);
    }

    //constructing the index datastructure from the provided indexFile
    // ANY TIME WE EXIT WITH AN ERROR AFTER THIS POINT WE MUST CALL index_deleteIndex() OR ELSE WE WILL LEAK MEMORY!!!!!!!!
    if (!index_loadIndex(indexFile)){
        fprintf(stderr, "The index couldn't be loaded\n");
        fclose(indexFile); // close the index file
        exit(1);
    }
    fclose(indexFile); // close the index file


    // calling query loop
    query_loop(pageDirectory);


}


query_loop(char *pageDirectory){

}


