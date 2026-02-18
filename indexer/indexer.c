
#include <stdio.h>
#include "indexer.h"

int main(int argc, char *argv[]){
    if (argc != 3){ // input count check for indexer command line arguments
        fprintf(stderr, "Input Error: Indexer takes 2 arguments-- pageDirectory indexFilename\n");
        exit(1);
    }

    //extracting arguments
    char *pageDirectory = argv[1];
    char *indexFilename = argv[2];

    if (pageDirectory == NULL ||  indexFilename ==NULL ){
        fprintf(stderr, "Input Error: NULL argument\n");
        exit(1);
    }

    

}

