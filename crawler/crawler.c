/*
*   crawler.c    Charles Lowney      CS 50, Lab 4 
*   
*   Crawler will run as follows:
*   parse the command line, validate parameters, initialize other modules
*   add seedURL to the bag of webpages to crawl, marked with depth=0
*   add seedURL to the hashtable of URLs seen so far
*   while there are more webpages in the bag:
*       extract a webpage (URL,depth) item from the bag
*       pause for one second
*       use pagefetcher to retrieve a webpage for that URL
*       use pagesaver to write the webpage to the pageDirectory with a unique document ID
*       if the webpage depth is < maxDepth, explore the webpage to find the links it contains:
*         use pagescanner to parse the webpage to extract all its embedded URLs
*         for each extracted URL:
*           normalize the URL (per requirements spec)
*           if that URL is internal (per requirements spec):
*             try to insert that URL into the *hashtable* of URLs seen;
*               if it was already in the table, do nothing;
*               if it was added to the table:
*                  create a new webpage for that URL, marked with depth+1
*                  add that new webpage to the bag of webpages to be crawled
*/

#include <stdio.h>
#include <stdlib.h>
#include <errno.h> // needed for str_to_int local function
#include <limits.h> // also needed for "    "       "
#include <stdbool.h>
#include <string.h>
#include "bag.h"
#include "hashtable.h"
#include "webpage.h"
#include "crawler.h"
#include "pagedir.h"

//global variables
int docID = 1;

//local function declarations
static int string_to_int(const char *string, int *out);
static void item_delete(void* todelete);


/* parses arguments and initializes other modules*/
int main(int argc, char *argv[]){

    //parsing the arguments
    char *seedURL;
    char *pageDirectory;
    int maxDepth;
    parseArgs(argc, argv, &seedURL, &pageDirectory, &maxDepth);
    
    //running the crawl function
    crawl(seedURL, pageDirectory, maxDepth);
    
    return 0;

}

static void parseArgs(const int argc, char* argv[], char** seedURL, char** pageDirectory, int* maxDepth){
    if (argc != 4){ // input count check for crawler command line arguments
        fprintf(stderr, "Input Error: Crawler takes 3 arguments-- seedURL pageDirectory maxDepth\n");
        exit(1);
    }

    //extracting arguments
    *seedURL = argv[1];
    *pageDirectory = argv[2];
    char *maxDepthString = argv[3];

    if (seedURL==NULL || pageDirectory==NULL || maxDepthString == NULL){
        fprintf(stderr, "Input Error: NULL argument\n");
        exit(1);
    }

    //converting max depth into an integer using our local function 
    int maxDepthConvert;
    if (string_to_int(maxDepthString, &maxDepthConvert) == 0){
        fprintf(stderr, "Input Error: maxDepth must be a valid integer\n");
        exit(1);
    }
    *maxDepth = maxDepthConvert;


    int depthLimit = 10;
    if (*maxDepth > depthLimit || *maxDepth < 0){
        fprintf(stderr, "Input Error: maxDepth must be a between 0 and %d\n", depthLimit);
        exit(1);
    }

    //initializaing stuff required for pagedir modules
    if(!pagedir_init(*pageDirectory)){
        fprintf(stderr, "Error initializing page directory\n");
        exit(1);
    }

     //verifying that the seed URL is internal
    //normalizeing url in order to do that^
    char *normalizedSeedURL = normalizeURL(*seedURL);
    if (normalizedSeedURL==NULL){
        fprintf(stderr, "failed to normalize Seed URL\n");
        exit(1);
    }
    // if seed URL isn't Internal
    if (!isInternalURL(normalizedSeedURL)){
        fprintf(stderr, "Seed URL must be internal\n");
        free(normalizedSeedURL);
        exit(1);
    }
    
    *seedURL = normalizedSeedURL;
    //caller must free ^^ later


}



static void crawl(char* seedURL, char* pageDirectory, const int maxDepth){
        
    //creating datastructures
    bag_t *toCrawl = bag_new();

    int hashtableSize = 200;
    hashtable_t *seenURLs = hashtable_new(hashtableSize);

    if(toCrawl == NULL || seenURLs == NULL){
        fprintf(stderr, "Error initializing datastructures\n");
        exit(1);
    }

    // adding the webpage from the seed URL to the bag
    webpage_t *seedPage = webpage_new(seedURL, 0, NULL); 
    bag_insert(toCrawl, seedPage);

    // adding the seedURL to our hashtable -- as a key we are using the URL and as a value using the document ID
    int* seedID = malloc(sizeof(int)); 
    *seedID = 1; 

    char *normalizedSeedURL = normalizeURL(seedURL);
    if (!hashtable_insert(seenURLs, normalizedSeedURL, seedID) || seedPage==NULL){ 
        fprintf(stderr, "Error populating datastructures\n");
        hashtable_delete(seenURLs, item_delete); //deleting the hashtable for memory management
        bag_delete(toCrawl, webpage_delete);
        webpage_delete(seedPage);
        exit(1);
    }
    free(normalizedSeedURL);

    // starting the crawl algorithm
    while(true){
        //extracting the next page from the bag
        webpage_t *nextPage = bag_extract(toCrawl);
        // printf("debug: extracted page from bag\n");

        //if the bag is empty we exit the loop
        if (nextPage == NULL) { break; }

        //getting the HTML from the webpage
        if (webpage_fetch(nextPage)){ // if the fetch was successful
            
            char *nextPageURL = webpage_getURL(nextPage);
            //save teh webpage to pageDirectory
            char* normalizedNextPageURL = normalizeURL(nextPageURL);
            // printf("debug: %s\n", normalizedNextPageURL);
            int *nextPageIDPointer = hashtable_find(seenURLs, normalizedNextPageURL); 
            free(normalizedNextPageURL);
            normalizedNextPageURL=NULL;

            if (nextPageIDPointer == NULL){
                fprintf(stderr, "error getting ID from hashtable\n");
                exit(1);
            }

            // printf("debug: writing directory\n");
            pagedir_save(nextPage, pageDirectory,  *nextPageIDPointer);

            //if the webpage is not at maxdepth, pageScn that HTML
            if (webpage_getDepth(nextPage) < maxDepth){
                pageScan(nextPage, toCrawl, seenURLs);
            }
        }
        else{
            // printf("debug: failed fetch on %s\n", webpage_getURL(nextPage));
        }
        webpage_delete(nextPage);

    }
    //delete the hashtable
    hashtable_delete(seenURLs, item_delete);
    seenURLs=NULL;
    
    //delete the bag
    bag_delete(toCrawl, webpage_delete);
    toCrawl=NULL;
}



static void pageScan(webpage_t* page, bag_t* pagesToCrawl, hashtable_t* pagesSeen){
    // while there is another URL in the page
    int pos = 0;
    while (true){
        //getting next URL in the page
        char* nextURL = webpage_getNextURL(page, &pos);
        if (nextURL == NULL){ break; }

        //normalizeing url
        char *normalizedURL = normalizeURL(nextURL);
        if (normalizedURL==NULL){ // this is not a fatal error and program shouldn't exit, instead we ignore this URL and continue
            fprintf(stderr, "failed to normalize URL: %s\n", nextURL); 
            free(nextURL);
            continue;
        }

        if (hashtable_find(pagesSeen, normalizedURL) != NULL){ //if the URL is already seen in the hashtable we skip it
            free(nextURL);
            free(normalizedURL);
            continue;
        }
        
        // if that URL is Internal,
        if (isInternalURL(normalizedURL)){
            //	 insert the webpage into the hashtable
            int *newID = malloc(sizeof(int));
            if (newID == NULL){
                fprintf(stderr, "error allocating int ID key\n"); 
                free(normalizedURL);
                free(nextURL);
                exit(1);
            }
            //marking URL as seend and inserting the page into the bag
            
            if (hashtable_insert(pagesSeen, normalizedURL, newID)){ //if insert is successful
                //incrementing doc id and updating newID with it if successful insert
                docID++;
                *newID = docID;

                //create a webpage_t for it at parent depth +1
                webpage_t *newPage = webpage_new(normalizedURL, webpage_getDepth(page)+1, NULL);
                if (newPage==NULL){
                    fprintf(stderr, "Error creating a new page\n");
                    free(normalizedURL);
                    free(nextURL);
                    free(newID);
                    exit(1);
                }

                //insert the webpage into the bag
                bag_insert(pagesToCrawl, newPage);
                // printf("debug: inserted page into bag\n");
                normalizedURL = NULL;
            } else{ 
                free(newID); 
            }
            
        } else{ free(normalizedURL); }
        // free the URL
        if (nextURL != NULL){
            free(nextURL);
            nextURL = NULL;
        }
        
    }
	
}


/*  puts the converted int in the pointer passed in
*   returns 0 on failure, 1 on success
*/
static int string_to_int(const char *string, int *out) {
    if (!string || *string == '\0') return 0;

    char *end;
    errno = 0;
    long v = strtol(string, &end, 10);

    if (end == string){ return 0; } // if there's nothing in the string
    if (*end != '\0'){ return 0; } //if there's trailing stuff at the end of the string
    if (errno == ERANGE){ return 0; }          // out of range for long
    if (v < 0 || v > INT_MAX){ return 0; }     // reject negative / overflow for int

    *out = (int)v;
    return 1;
}

// this function is reqired to free hashtable items of type string
static void item_delete(void* todelete){
    free(todelete);
}