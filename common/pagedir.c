#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>
#include "bag.h"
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

}

