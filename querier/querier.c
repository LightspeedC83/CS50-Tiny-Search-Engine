
#include <stdio.h>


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


    // Verifying indexFilename is valid
    FILE *indexFile = fopen(indexFilename, "r");
    if (indexFile == NULL){
        fprintf(stderr, "The indexFilename cannot be read\n");
        exit(1);
    }


    // calling query loop
    query_loop(pageDirectory, indexFile);


}


query_loop(char *pageDirectory, FILE *indexFile){

}


