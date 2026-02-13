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
#include <errno.h>
#include <limits.h>
#include "bag.h"
#include "hashtable.h"
#include "webpage.h"
#include "crawler.h"

//local function declarations
static int string_to_int(const char *string, int *out);


/* parses arguments and initializes other modules*/
int main(int argc, char *argv[]){

    if (argc != 4){ // input count check for crawler command line arguments
        fprintf(stderr, "Input ErrorCrawler takes 3 arguments-- seedURL pageDirectory maxDepth\n");
        return 1;
    }

    //extracting arguments
    char *seedURL = argv[1];
    char *pageDirectory = argv[2];
    char *maxDepthString = argv[3];

    //converting max depth into an integer using our local function 
    int maxDepth;
    if (string_to_int(maxDepthString, &maxDepth) == 0){
        fprintf(stderr, "Input maxDepth must be a valid integer\n");
        return 1;
    }
    
    //creating datastructures
    bag_t *toCrawl = bag_new();

    int hashtableSize = 200;
    hashtable_t *seenURLs = hashtable_new(hashtableSize);

    if(toCrawl == NULL || seenURLs == NULL){
        fprintf(stderr, "Error initializing datastructures\n");
        return 1;
    }

    // setting datastructure's initial state
    

    return 0;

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