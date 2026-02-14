/*
*   pagdir.c    Charles Lowney      CS 50, Lab 4 
*   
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

