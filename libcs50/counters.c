/* 
 *  counters.c module - Chase Lowney - CS50 - 2/6/26
 *
 * A "counter set" is a set of counters, each distinguished by an integer key.
 * It's a set - each key can only occur once in the set - but instead of
 * storing (key,item) pairs, it tracks a counter for each key.  It starts
 * empty. Each time `counters_add` is called on a given key, that key's
 * counter is incremented. The current counter value can be retrieved by
 * asking for the relevant key.
 * 
 */

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "counters.h"
#include "mem.h"

// declaring structs

typedef struct counternode{
    //counter struct definition. In counter.h we alias struct counter to counters_t
    int key;
    int count;
    struct counternode *next;

} counternode_t;

struct counters{
    //counters struct definition. In counters.h we alias struct counter to counters_t
    struct counternode *head;
};

//declaring local function
static counternode_t* create_counternode(const int key, int value);

//local funtions
static counternode_t* create_counternode(const int key, int value){
    /*
    creates a counter node with key and count values and NULL as the pointer to the next node
    */
    counternode_t *new_node = mem_malloc(sizeof(counternode_t));
    if(new_node==NULL){return NULL;}// if there was an error creating the new node struct

    new_node->key=key;
    new_node->count=value;

    new_node->next = NULL;

    #ifdef MEMTEST
        mem_report(stdout, "Counters Node Created");
    #endif

    return new_node;
}

//module functions
counters_t* counters_new(void){
    counters_t *newcounters = mem_malloc(sizeof(counters_t));
    if (newcounters == NULL){//if there was an error allocating struct pointer
        return NULL;
    }
    newcounters->head = NULL;
    return newcounters;
}


// increment the counter indicated by the the key - return 0 on error or count matching key otherwise
int counters_add(counters_t* ctrs, const int key){
    if (ctrs==NULL || key<0){ //if the input is bad
        return 0;
    }

    if (ctrs->head == NULL){//if counters is empty
        ctrs->head = create_counternode(key,1);
        if (ctrs->head == NULL){return 0;}
        return ctrs->head->count;
    }

    counternode_t *current_node = ctrs->head;
    while (current_node->next != NULL){ //iterating through the linked list of coutnernodes
        if(current_node->key == key){ //if we find the key
            current_node->count++;
            return current_node->count;
        }
        current_node=current_node->next;
    }
    //because the last node in the linked list will have a NULL next node the key check didn't run and so we must check it here
    if(current_node->key == key){ 
        current_node->count++;
        return current_node->count;
    }

    //if we get to the end of the linked list without finding the key, we add a counternode with that key to the linked list
    current_node->next = create_counternode(key,1);
    if (current_node->next == NULL){ //if the node we just created is still NULL, there was an error 
        return 0;
    }
    return current_node->next->count;   
}


// Returns current value of counter associated with the given key.
int counters_get(counters_t* ctrs, const int key){
    if (ctrs==NULL || key<0){ //if the input is bad
        return 0;
    }

    counternode_t *current_node = ctrs->head;
    if (current_node==NULL){return 0;} //if the linked list is empty

    while(current_node->key != key){
        if (current_node->next == NULL){ //we have reached teh end of the list
            return 0;
        }
        current_node=current_node->next; //move on to next node, the current node doesn't have it else the loop would have exited
    }
    //loop only exits if we find the key, so we will return current nodes'count
    return current_node->count;

}


//Set the current value of counter associated with the given key.
bool counters_set(counters_t* ctrs, const int key, const int count){
    if (ctrs==NULL || key<0 || count<0){ //if the input is bad
        return false;
    }

    if (ctrs->head == NULL){//if counters is empty
        ctrs->head = create_counternode(key,count);
        if (ctrs->head == NULL){return false;} //if error with memory
        return true;
    }

    counternode_t *current_node = ctrs->head;
    while (current_node->next != NULL){ //iterating through the linked list of coutnernodes
        if(current_node->key == key){ //if we find the key
            current_node->count = count;
            return true;
        }
        current_node=current_node->next;
    }
    //because the last node in the linked list will have a NULL next node the key check didn't run and so we must check it here
    if(current_node->key == key){ 
        current_node->count = count;
        return true;
    }

    //if we get to the end of the linked list without finding the key, we add a counternode with that key to the linked list
    current_node->next = create_counternode(key,count);
    if (current_node->next == NULL){ //if memeroy error
        return false;
    }
    return true;

}


//Print all counters; given the output file.
void counters_print(counters_t* ctrs, FILE* fp){
    if (fp==NULL){ //if the input is bad
        return;
    }
    if (ctrs==NULL){ //if ctrs is null
        fputs("(null)\n", fp);
        return;
    }
    fputs("{", fp);
    counternode_t *current_node = ctrs->head;
    while (current_node!=NULL){
        fprintf(fp, "%d=%d", current_node->key, current_node->count);
        current_node = current_node->next; //going to next node
        //check to prevent trailing comma
        if (current_node!=NULL){
            fputs(",\n", fp);
        }
    }
    fputs("}\n", fp);

}


// Iterate over all counters in the set and call passed in itemfunc once for each item, with (arg, key, count).
void counters_iterate(counters_t* ctrs, void* arg, void (*itemfunc)(void* arg, const int key, const int count)){
    if (ctrs==NULL || itemfunc==NULL){ //if bad input 
        return;
    }

    counternode_t *current_node = ctrs->head;
    while (current_node!=NULL){ //iterate through linked list
        itemfunc(arg, current_node->key, current_node->count); //calling itemfunc
        current_node = current_node->next; //going to next node
    }
}


void counters_delete(counters_t* ctrs){
    if (ctrs==NULL){
        return;
    }
    //freeing the counternode_t structs in the linked list
    counternode_t *current_node = ctrs->head;
    while (current_node!=NULL){ //iterate through linked list
        counternode_t *next_node = current_node->next;
        mem_free(current_node);
        current_node = next_node; //going to next node
    }
    //freeing the counters_t struct
    mem_free(ctrs);
    ctrs=NULL;

    #ifdef MEMTEST
        mem_report(stdout, "End of counters_delete");
    #endif

}
