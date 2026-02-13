

#ifndef __CRAWLER_H
#define __CRAWLER_H

#include <stdio.h>
#include "bag.h"
#include "webpage.h"

/* loops over pages to explore, until the list is exhausted*/
void crawler(bag_t* unexploredPages);

/* fetches a page from a URL*/
webpage_t* pagefetcher(char* URL);

/* extracts URLs from a page and processes each one
 * used to parse the webpage to extract all its embedded URLs
 */
bag_t* pagescanner(webpage_t* webpage);

/* outputs a page to the the appropriate file*/
void pagesaver(webpage_t* webpage, FILE* fp);

#endif