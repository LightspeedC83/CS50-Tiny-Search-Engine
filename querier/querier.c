
#include <stdio.h>
#include <string.h>
#include "index.h"
#include "pagedir.h"
#include "word.h"
#include "set.h"
#include <ctype.h> //needed for isspace() and isalpha() functions


//local function declarations
static bool is_blank_line(char *s);
static bool is_all_alpha(char *s);
static int split_words(char *line, char *words[], int max_words);
static void find_max(void *arg, const char *key, void *item);
static void itemdelete_basic(void* item);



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

    //verifying that pageDirectory/1 exists
    // formatting the string for pageDirectory/1
    char *docIDMarker = "/1";
    char  docIDFP[strlen(pageDirectory)+strlen(docIDMarker)+1];
    int n = snprintf(docIDFP, sizeof(docIDFP), "%s%s", pageDirectory,docIDMarker);
    if (n <0 || (size_t)n >= sizeof(docIDFP)){
        fprintf(stderr, "Error: could not format the pageDirectory/1 string\n");
        exit(1);
    }
    
    // trying to open the pageDirectory/1 file 
    FILE *docID1File = fopen(docIDFP, "r");
    if (docID1File != NULL){ //if the crawler marker file exists
        fclose(docID1File); 
    } else { //if it doesn't
        fprintf(stderr, "Input Error: PageDirectory/1 could not be read\n");
        exit(1);
    }


    // Verifying indexFilename is valid
    FILE *indexFile = fopen(indexFilename, "r");
    if (indexFile == NULL){
        fprintf(stderr, "The indexFilename cannot be read\n");
        exit(1);
    }

    //constructing the index datastructure from the provided indexFile
    if (!index_loadIndex(indexFile)){
        fprintf(stderr, "The index couldn't be loaded\n");
        fclose(indexFile); // close the index file
        exit(1);
    }
    fclose(indexFile); // close the index file

    // IMPORTANT: ANY TIME WE EXIT WITH AN ERROR AFTER THIS POINT WE MUST CALL index_deleteIndex() OR ELSE WE WILL LEAK MEMORY!!!!!!!!


    // calling query loop
    query_loop(pageDirectory);

    return(0); //query_loop finished without exiting err; EOF reached on stdin THIS IS OUR GOOD EXIT
}


query_loop(char *pageDirectory){
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != EOF){

        if (is_blank_line(line)){ continue; } //igore blank line inputs

        //verifying that the query is all alpha (or spaces)
        if (!is_all_alpha(line)){
            fprintf(stderr, "Query Input Error: input included a nonalpha character");
            continue;
        }
        //now we know that the input only constans letters and spaces

        //now we're going to normalize the line (ie. make it all lowercase) before we convert it into an array
        char *norm_line = normalizeWord(line); // IMPORTANT: MUST FREE norm_line after this call!!!
        
        //convert the norm_line into an array of words
        char *words[strlen(norm_line)];  
        int num_words_allocated = split_words(norm_line, words, strlen(norm_line));
        
        //free norm_line now that we have the array
        free(norm_line);

        // now we check words for syntax issues (ie. two keywords next to eachtoher, keyword starting or ending query)
        bool previous_word_keyword = true; // a key words are: "and", "or"
        for (int i = 0; i < num_words_allocated; i++){
            if (strcmp(words[i], "and") || strcmp(words[i], "or")){ // if the current word is a keyword 
                if (previous_word_keyword){ // if the previous word was a keyword
                    fprintf(stderr, "Query Input Error: keywords 'and' and 'or' cannot be next to eachother or begin or end a query");
                    continue;
                }
                if ( i == num_words_allocated-1){ //if we're at the end (and we are on a keyword)
                    fprintf(stderr, "Query Input Error: keywords 'and' and 'or' cannot be next to eachother or begin or end a query");
                    continue;
                }
                previous_word_keyword = true;
            } else{ // if the current word isn't a keyword
                previous_word_keyword = false;
            }
        }

        //now we know that the syntax is correct, we can do our search
        answer_query(words);

        //FREE words array !!!
        for (int i = 0; i < num_words_allocated; i++) { free(words[i]); }
    }
}


void answer_query(char *words[]){
    set_t *results = match_query(words); //results is a set with string keys and int* values (ie pointers to an integer)
    if (results == NULL){ // if no documents match
        fprintf(stdout, "no documents match");
    }

    //print results in order of their numerical value
    while (true){
        //initialize the tracking struct
        max_key_value_t tracker;
        tracker.best_key = NULL;
        tracker.best_value = NULL;
        set_iterate(results, &tracker, find_max);

        if (*(tracker.best_value) == 0){ // if there is only 0 values left in the set, we're done
            break;
        }

        //getting the url of the best key
        webpage_t *page = pagedir_load(tracker.best_key);
        char *url = NULL;
        if (page != NULL){
            url = webpage_getURL(page);
            if (url == NULL){
                url = "[URL couldn't be loaded]";
            }
        } else {
            url = "[URL couldn't be loaded]";
        }
        // printing the best value (ie. rank), best key (ie. pageDirectory/docID), url
        fprintf(stdout, "%d %s %s", *tracker.best_value, tracker.best_key, url);

        *(tracker.best_value) = 0; //setting the value of the highest ranked key to 0

    }
    //delete/free the results set
    set_delete(results, itemdelete_basic);
}




set_t* match_query(char *words[]){

}


//// Helper functions for query_loop ////


/*
*   Returns true if the string only consists of spaces
*/
static bool is_blank_line(char *s){
    while (*s) {
        if (!isspace((unsigned char)*s)){
            return false;   //found a non-whitespace char
        }
        s++;
    }
    return true;           // all whitespace (or empty)
}


/*
* returns true if all characters in the inputted string are alpha or space
*/
static bool is_all_alpha(char *s){
    while (*s) {
        if (!isspace((unsigned char)*s) && !isalpha((unsigned char)*s)){
            return false;   //found a non-alpha char (that isn't a space)
        }
        s++;
    }
    return true; // all letters (or spaces)
}


/*
* this function splits a line into an array of the words that composes it 
* the returned words[i] pointers point into line. So line must remain valid and unchanged while words[] is used
*/
static int split_words(char *line, char *words[], int max_words)
{
    int n = 0;
    char *p = line; //creating a pointer to the first character in the line

    while (*p != '\0') { //while the pointer isn't at the end of the string
        while (*p && isspace((unsigned char)*p)){ p++; }   // skip whitespace
        if (*p == '\0') { break; } //if after skipping the white space, we arrive at the end

        if (n >= max_words) { break; }
        
        const char *start = p; //start is a pointer into the line string at the start of the word
        while (*p != '\0' && !isspace((unsigned char)*p)) { p++; } // scan to word end
        size_t word_length = (size_t)(p - start);

        char *word = malloc(word_length + 1);
        if (word == NULL){
            fprintf(stderr, "Splitwords Error: Unable to allocate memory\n");
            exit(1);
        }

        memcpy(word, start, word_length);
        word[word_length] = '\0';

        words[n] = word;
        n++;                     
    }
    return n;
    
}


///// helper functions for answer_query /////

// helper function for deleting a set
static void itemdelete_basic(void* item){
    free(item);
}

//helper struct for max item in set tracking
typedef struct max_key_value{
    const char *best_key;
    int *best_value;
} max_key_value_t;

/* helper function for answer_query, finds the item in set with max value*/
static void find_max(void *arg, const char *key, void *item){
    max_key_value_t *tracker = arg;
    int *value = item;

    if (tracker->best_value == NULL || *value > *(tracker->best_value)) {
        tracker->best_key = key;   
        tracker->best_value = value;
    }
}