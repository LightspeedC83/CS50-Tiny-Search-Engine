/*
*   pagdir.c    Charles Lowney      CS 50, Lab 4 
*   
*   updated with pagedir_load for lab6 by Charles Lowney 2/26/26
*/

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h> //needed for mkdir error checking
#include <sys/stat.h> //needed for mkdir
#include "webpage.h"
#include "pagedir.h"


bool pagedir_init(const char* pageDirectory){
    if (pageDirectory == NULL || pageDirectory[0] == '\0') { // if pageDirectory or is an empty string
        return false;
    }

    //creating the pageDirectory if it doesn't exist
    //mkdir returns 0 on success and the 0755 is a number meaning owner can read/write/enter; everyone else can read/enter
    errno = 0;
    if (mkdir(pageDirectory, 0755) != 0 && errno != EEXIST){ // if mkdir fails and the error number does not indicate that the directory already exists
        return false;
    }

    const char *marker = "/.crawler";
    char path[strlen(pageDirectory) + strlen(marker) + 1];
    snprintf(path, sizeof(path), "%s%s", pageDirectory, marker);

    FILE *fp = fopen(path, "w");
    if (fp == NULL) { // if we fail to open the file path
        return false;
    }

    fclose(fp);
    return true;
}


void pagedir_save(const webpage_t* page, const char* pageDirectory, const int docID){
    char buffer[32];
    if (snprintf(buffer, sizeof(buffer), "%d", docID) < 0) {
        fprintf(stderr, "Error converting docID to string\n");
        exit(1);
    }

    char path[strlen(pageDirectory) + strlen(buffer) + 2];
    if (snprintf(path, sizeof(path), "%s/%s", pageDirectory, buffer) < 0) {
        fprintf(stderr, "Error building path\n");
        exit(1);
    }


    FILE *fp = fopen(path, "w");
    if (fp==NULL){
        fprintf(stderr, "Error with filepath in pagedir_save\n");
        exit(1);
    }

    fprintf( fp, "%s\n%d\n", webpage_getURL(page), webpage_getDepth(page));
    fprintf(fp, "%s", webpage_getHTML(page));
    fclose(fp);
}



webpage_t* pagedir_load(FILE* pageFile){
    if (pageFile==NULL){
        return NULL;
    }

    // we get the website URL from the file
    int bufferSize = 1024;
    char buffer[bufferSize];
    fgets(buffer, bufferSize, pageFile);
    buffer[strcspn(buffer, "\n")] = '\0'; //replacing the newline at the end with string terminator

    char *url = malloc(strlen(buffer) + 1); // we have to allocate memory for the url becasue webpage_delete tries to free the url
    strcpy(url, buffer); //copying the url from the buffer into the allocated memory

    char tmp[1024];
    fgets(tmp, sizeof(tmp), pageFile);  // iterating past line 2 so next file operation starts on line 3 (html part)
    int depth = atoi(tmp);

    long start = ftell(pageFile); //finding the start of the html part of the file

    fseek(pageFile, 0, SEEK_END); //seeking to the end, getting size of bytes contained
    long end = ftell(pageFile);

    fseek(pageFile, start, SEEK_SET); //going back to the start

    size_t size_html_part = (size_t)(end - start); //getting the size of the html part of the file
    char *html = malloc(size_html_part + 1); //allocating memory
    fread(html, 1, size_html_part, pageFile); //reading from start to end into our allocated memory
    html[size_html_part] = '\0'; //ending with a null terminating character

    if (html==NULL){
        fprintf(stderr, "Pagedir Error: unable to read html from file");
        return NULL;
    }

    webpage_t *page = webpage_new(url, depth, html);
    if (page==NULL){
        fprintf(stderr, "Pagedir Error: unable to create webpage from file");
        return NULL;
    }

    return page;
}

