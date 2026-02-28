/*
*   querier.c    Charles Lowney      CS 50, Lab 5    2/26/26
*   
*   The TSE Querier is a standalone program that reads the index file
*   produced by the TSE Indexer, and page files produced by the TSE Querier,
*   and answers search queries submitted via stdin.
*   
*   The querier reads one query per line from stdin until EOF, cleans it 
*   (ignoring blank lines and lowercasing), and validates it against the BNF syntax
*   where "and" binds tighter than "or" and "and" may be implicit between adjacent words. 
*   For each valid query it uses the index to find all documents that satisfy the query, 
*   computes scores using "min" for AND-sequences and "sum" for OR, then prints the matching
*   documents ranked by decreasing score (score, docID, URL) or prints "No documents match." 
*   if none satisfy the query.
*/


#include <stdio.h>
#include <string.h>
#include "querier.h"
#include "index.h"
#include "pagedir.h"
#include "word.h"
#include "set.h"
#include <ctype.h> //needed for isspace() and isalpha() functions


//local function declarations
static bool is_blank_line(char *s);
static bool is_all_alpha(char *s);
static int split_words(char *line, char *words[], int max_words);
static bool is_keyword(char* word);
static void find_max(void* arg, const int key, const int count);
static counters_t *intersect_min(counters_t *ctrs1, counters_t *ctrs2);
static void intersect_min_helper(void* arg, const int key, const int count);
static int minimum(int a, int b) ;
static counters_t *union_sum(counters_t *ctrs1, counters_t *ctrs2);
static void union_sum_helper(void* arg, const int key, const int count);

//struct declarations:

//helper strcut for matchq_uery() functions
typedef struct counters_holder{
    counters_t* source;
    counters_t* destination;
} counters_holder_t;

//helper struct for max item in set tracking for answer_query() functions
typedef struct max_key_value{
    int best_key;
    int best_value;
} max_key_value_t;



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
    n = snprintf(docIDFP, sizeof(docIDFP), "%s%s", pageDirectory,docIDMarker);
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
        fprintf(stderr, "Input Error: The indexFilename cannot be read\n");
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

    index_deleteIndex();

    return(0); //query_loop finished without exiting err; EOF reached on stdin THIS IS OUR GOOD EXIT
}


void query_loop(char *pageDirectory){
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL){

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

        bool input_error = false;
        // now we check words for syntax issues (ie. two keywords next to eachtoher, keyword starting or ending query)
        bool previous_word_keyword = true; // a key words are: "and", "or"
        for (int i = 0; i < num_words_allocated; i++){
            if (strcmp(words[i], "and") == 0|| strcmp(words[i], "or") == 0){ // if the current word is a keyword 
                if (previous_word_keyword){ // if the previous word was a keyword
                    fprintf(stderr, "Query Input Error: keywords 'and' and 'or' cannot be next to eachother or begin or end a query\n");
                    input_error = true;
                    break;
                }
                if ( i == num_words_allocated-1){ //if we're at the end (and we are on a keyword)
                    fprintf(stderr, "Query Input Error: keywords 'and' and 'or' cannot be next to eachother or begin or end a query\n");
                    input_error = true;
                    break;
                }
                previous_word_keyword = true;
            } else{ // if the current word isn't a keyword
                previous_word_keyword = false;
            }
        }

        if(input_error){ 
            for (int i=0; i<num_words_allocated; i++) free(words[i]);  
            continue; 
        }
        
        //now we print out the user's query
        fprintf(stdout, "Query: \"");
        for (int i = 0; i < num_words_allocated; i++) {
        fprintf(stdout, "%s", words[i]);
        if (i == num_words_allocated-1) break;

        if (!is_keyword(words[i]) && !is_keyword(words[i+1])) {
            fprintf(stdout, " and ");
        } else {
            fprintf(stdout, " ");
        }
        }
        fprintf(stdout, "\"\n");

        //now we know that the syntax is correct, we can do our search
        answer_query(pageDirectory, words, num_words_allocated);

        //FREE words array !!!
        for (int i = 0; i < num_words_allocated; i++) { free(words[i]); }
    }
}


void answer_query(char *pageDirectory, char *words[], int num_words){
    counters_t *results = match_query(words, num_words); //results is a counters datatype with docID keys and counts that are the score/rank for that docID
    

    //print results in order of their numerical value
    int num_iterations = 0;
    while (true){
        //initialize the tracking struct
        max_key_value_t tracker = { .best_key=0, .best_value=0 }; 
        counters_iterate(results, &tracker, find_max);

        
        if (tracker.best_value == 0){ // if there is only 0 values left in the counters, we're done
            if(num_iterations == 0){ //if we only just started
                fprintf(stdout, "no documents match\n");
            }
            break;
        }

        int best_docID = tracker.best_key;

        //constructing the document filepath
        char  docIDFP[strlen(pageDirectory)+strlen("/xxxx")+1];
        int n = snprintf(docIDFP, sizeof(docIDFP), "%s/%d", pageDirectory, best_docID);
        if (n <0 || (size_t)n >= sizeof(docIDFP)){
            fprintf(stderr, "Error: could not format the pageDirectory/x string\n");
            exit(1);
        }

        FILE *bestIDFile = fopen(docIDFP, "r");
        if (bestIDFile == NULL) {
            fprintf(stderr, "failed to open docID %d\n", best_docID);
            exit(1);
        }

        //getting the url of the best key
        webpage_t *page = pagedir_load(bestIDFile);
        fclose(bestIDFile);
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
        fprintf(stdout, "score %d doc %d: %s\n", tracker.best_value, best_docID, url);

        counters_set(results, best_docID, 0); //setting the value of the highest ranked key to 0
        webpage_delete(page);
        num_iterations++;
    }
    fprintf(stdout, "\n");
    //delete/free the results set
    counters_delete(results);
}

///// helper functions for answer_query /////

//helper struct for max item in set tracking
// //for reference:
// typedef struct max_key_value{
//     int best_key;
//     int best_value;
// } max_key_value_t;

/* helper function for answer_query, finds the item in set with max value*/
static void find_max(void* arg, const int key, const int count){
    max_key_value_t *tracker = arg;

    if (count > tracker->best_value) {
        tracker->best_key = key;   
        tracker->best_value = count;
    }
}



counters_t* match_query(char *words[], int num_words){
       
    counters_t *sum = counters_new(); // this will be the output scores datastructure
    counters_t *running_product = NULL; 

    for (int i=0;  i < num_words; i++ ){
        
        char* current_word = words[i];

        if (strcmp(current_word, "and") == 0){ // if the word we're on right now is "and", we continue, we treat two regular words as if there is an and between them so we can skip "and"s and only pay attention to "or"s
            continue;

        } else if(strcmp(current_word, "or") == 0){ // if the word we're on is "or"
            if (running_product != NULL){
                counters_t* newSum = union_sum(sum, running_product);
                counters_delete(sum);
                sum = newSum;

                counters_delete(running_product);
                running_product = NULL;
            }
            continue;

        } else{ // the current word is a word 
            counters_t *current_word_counters = index_getCountersCopy(current_word);

            if (running_product == NULL){
                running_product = current_word_counters;
            } else{
                counters_t *new_running_product = intersect_min(running_product, current_word_counters);
                counters_delete(running_product);
                running_product = new_running_product;
                counters_delete(current_word_counters);
            }
        }
    }

    //now we've reached the end of our words array, we check if there is any running product left over, if so we unionon it with the sum
    if (running_product != NULL){
        counters_t* newSum = union_sum(sum, running_product);
        counters_delete(sum);
        sum = newSum;
        
        counters_delete(running_product);
    }

    //now the sum counters datastructure is of the form of docID keys and score counts 
    return sum;
}

///// helper functions for match query /////

// //for reference:
// typedef struct counters_holder{
//     counters_t* source;
//     counters_t* destination;
// } counters_holder_t;


/*
*   Used for the match_query() function
*   returns a counters datstructure that:
*   -- keeps only docIDs present in both
*   -- the count for a docID is the minimum value across both inputs
*   
*   The caller is RESPONSIBLE for freeing the returned counters datastructure
*   This returns a new datastructure and neither input is freed
*/
static counters_t *intersect_min(counters_t *ctrs1, counters_t *ctrs2){
    counters_t *intersection = counters_new();
    
    counters_holder_t *holder = malloc(sizeof(*holder));
    if (holder == NULL) {fprintf(stderr, "Memory allocation failure"); exit(1);}
    holder->source = ctrs2;
    holder->destination = intersection;

    counters_iterate(ctrs1, holder, intersect_min_helper);

    free(holder);
    return intersection;

}

static void intersect_min_helper(void* arg, const int key, const int count){
    counters_holder_t *holder = (counters_holder_t*)arg;
    int ctrs2_count = counters_get(holder->source, key);

    if (ctrs2_count > 0){ //if the other counter has this same docID key
        counters_set(holder->destination, key, minimum(ctrs2_count, count)); // setting the destination counters value for this document to be the minimum of the two inputted counters
    }
     
}

static int minimum(int a, int b) { 
    if (a > b){
        return b;
    } else{
        return a;
    }
}



/*
*   Used for the match_query() function
*   returns a counters datstructure that:
*   -- includes docIDs present in either 
*   -- the count for a docID is the sum of values across both inputs
*   
*   The caller is RESPONSIBLE for freeing the returned counters datastructure
*   This returns a new datastructure and neither input is freed
*/
static counters_t *union_sum(counters_t *ctrs1, counters_t *ctrs2){
    counters_t *sum = counters_new();
    
    counters_holder_t *holder = malloc(sizeof(*holder));
    if (holder == NULL) {fprintf(stderr, "Memory allocation failure"); exit(1);}
    holder->source = ctrs2;
    holder->destination = sum;

    counters_iterate(ctrs1, holder, union_sum_helper);

    holder->source = ctrs1;
    counters_iterate(ctrs2, holder, union_sum_helper);

    free(holder);
    return sum;
}  

static void union_sum_helper(void* arg, const int key, const int count){
    counters_holder_t *holder = (counters_holder_t*)arg;

    //if the other counters datastructure (holder->source) doesn't have the key it returns 0 and we can just use that in the sum!
    counters_set(holder->destination, key, count + counters_get(holder->source, key));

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
* the returned words[i] ARE ALLOCATED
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


static bool is_keyword(char* word) {
    return (strcmp(word,"and")==0 || strcmp(word,"or")==0);
}
