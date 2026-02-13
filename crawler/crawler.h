

#ifndef __CRAWLER_H
#define __CRAWLER_H

#include <stdio.h>
#include "bag.h"
#include "webpage.h"

/* The main function simply calls parseArgs and crawl, then exits zero. */
int main(const int argc, char* argv[]);

/*
*   Given arguments from the command line, extract them into the function parameters; return only if successful.
*       - for seedURL, normalize the URL and validate it is an internal URL
*       - for pageDirectory, call pagedir_init()
*       - for maxDepth, ensure it is an integer in specified range
*       - if any trouble is found, print an error to stderr and exit non-zero.
*/
static void parseArgs(const int argc, char* argv[], char** seedURL, char** pageDirectory, int* maxDepth);

/*
*   -initialize the hashtable and add the seedURL
*   -initialize the bag and add a webpage representing the seedURL at depth 0
*   -while bag is not empty
*   	--pull a webpage from the bag
*   	--fetch the HTML for that webpage
*   	--if fetch was successful,
*   		---save the webpage to pageDirectory
*   		---if the webpage is not at maxDepth,
*   			----pageScan that HTML
*   	--delete that webpage
*   -delete the hashtable
*   -delete the bag
*/
static void crawl(char* seedURL, char* pageDirectory, const int maxDepth);


/*
*   -while there is another URL in the page
*   	--if that URL is Internal,
*   		---insert the webpage into the hashtable
*   		---if that succeeded,
*   			----create a webpage_t for it
*   			----insert the webpage into the bag
*   	--free the URL
*/
static void pageScan(webpage_t* page, bag_t* pagesToCrawl, hashtable_t* pagesSeen);


#endif