
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h> //required for the tolower function
#include "word.h"

char* normalizeWord(char *word){
    if (word == NULL) {return NULL;}
        
    int len = strlen(word);

    char *output = malloc(len + 1);  // allocating memory for normalized word
    
    if (output == NULL) return NULL;
    
    //making each character in the word lowercase and copying them to the output
    for (int i = 0; i < len; i++) {
        output[i] = tolower(word[i]); 
    }
    output[len] = '\0';
    
    return output;

}

