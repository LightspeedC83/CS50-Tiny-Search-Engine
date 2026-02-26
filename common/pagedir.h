#ifndef __PAGEDIR_H
#define __PAGEDIR_H

#include <stdio.h>
#include <stdbool.h>
#include "bag.h"
#include "webpage.h"
/*
*   construct the pathname for the .crawler file in that directory
*   open the file for writing; on error, return false.
*   close the file and return true.
*/
bool pagedir_init(const char* pageDirectory);

/*
*   construct the pathname for the page file in pageDirectory
*   open that file for writing
*   print the URL
*   print the depth
*   print the contents of the webpage
*   close the file
*/
void pagedir_save(const webpage_t* page, const char* pageDirectory, const int docID);


/*
*   Given an open file created by the crawler (with first line URL, second line depth, third line and beyond HTML),
*   this function will create a webpage from that and return it. 
*
*   The USER is responsible for freeing the webpage that this function creates
*   The USER is responsible for closing the file   
*/
webpage_t* pagedir_load(FILE* pageFile);

#endif